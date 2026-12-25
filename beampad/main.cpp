// BeamPad – ESP32 based DMX512 controller with a phone-friendly web UI.
//
// - DMX output on UART2 (TX = GPIO17) through a 3.3 V RS485 module (MAX3485)
// - WiFi: own access point (AP) + optionally joins the home WiFi as well
// - Web UI (index_html.h), WebSocket for live control
// - Scenes and shows stored in flash (LittleFS), playback without a phone; show steps run by time or wait for the GO button
// - On power-up: the defaults, a chosen show, or the last state
// - Movement, color and brightness effects, side by side, on top of the live values, scenes and shows, timed by a tap tempo
// - Palettes: saved positions, colors, gobos, focus, prism and other settings; scenes made with one follow it when it changes
// - Pads: big buttons that start a scene, a show, an effect or a palette; they latch, or work only while held down
// - Faders: bring in a scene on top of the light (HTP), or dim a group of fixtures
// - Highlight and Locate: find and aim a fixture while the others are dark
// - Firmware update over WiFi (OTA) from the web UI or the Arduino IDE, with rollback if the new version does not start
// - Status LED on the board (RGB)
// - Status of the ESP32 itself for the Settings tab: chip temperature, WiFi, memory, uptime
// - Optional Art-Net and sACN (E1.31) input (so QLC+ or a lighting desk can control it over the network)

#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_timer.h>
#include <WiFiUdp.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>
#include <LittleFS.h>
#include <esp_heap_caps.h>
#include <esp_netif.h>
#include <lwip/igmp.h>
#define ARDUINOJSON_SLOT_ID_SIZE 4   // the default allows 65535 values, too few for many scenes with many fixtures
#include <ArduinoJson.h>   // must come before ESPAsyncWebServer, otherwise the library resolver misses it
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <vector>
#include "index_html.h"

#if !CONFIG_IDF_TARGET_ESP32S3
#error "BeamPad needs an ESP32-S3 (Tools > Board > ESP32S3 Dev Module)"
#endif

// ---------------------------------------------------------------- Pinout
#define DMX_TX_PIN 17   // -> RS485 module DI (on EN/RXD/TXD-labelled modules: RXD)
#define DMX_RX_PIN 16   // unused (module RO pin, no need to connect)
#define DMX_DE_PIN 4    // -> RS485 module DE + RE tied together (or EN). HIGH = transmit
static const uint8_t RGB_PINS[] = { 48, 38 };   // RGB LED of the S3 boards: GPIO48 or, on newer ones, GPIO38. Both get the signal.
#if ESP_ARDUINO_VERSION < ESP_ARDUINO_VERSION_VAL(3, 1, 0)
#define rgbLedWrite neopixelWrite
#endif

#define MAXCH 32        // max channels per fixture
#define MAXFIX 48       // max fixtures. The web UI keeps their masks in JavaScript numbers, which are exact up to 53 bits
#define MAXV 512        // max channels of all fixtures together
#define MAXPADS 48
#define MAXPALS 128
#define MAXSUBS 16
#define FW_VERSION "1.19.0"
// The web UI looks for this marker in a .bin file to check that it is BeamPad for the right chip
static const char FW_MARK[] = "BEAMPAD-FW|" FW_VERSION "|" CONFIG_IDF_TARGET "|";

// ---------------------------------------------------------------- Data structures
typedef uint64_t Mask;  // a set of fixtures: bit k = fixture k
static inline Mask fbit(size_t k) { return (Mask)1 << k; }

struct Channel { String name; String type; uint8_t def; bool fade; int16_t hi; };   // hi: value for Highlight, -1 = by its type
struct Fixture { String name; uint16_t start; std::vector<Channel> ch; uint16_t off; uint16_t panDeg, tiltDeg;   // panDeg/tiltDeg: full range of movement
  bool panInv, tiltInv; uint8_t panMin, panMax, tiltMin, tiltMax;   // mounted the other way round; limits as shown on the pad (0..255)
  uint32_t model; };           // the same for fixtures with the same channel types: these can share a palette

// Effects. "beats" = length of one cycle in beats, "mask" = bit k set: runs on fixture k
enum MoveType  : uint8_t { MV_OFF, MV_CIRCLE, MV_EIGHT, MV_WAVE, MV_SWEEP, MV_RANDOM, MV_TRIANGLE, MV_SQUARE, MV_ELLIPSE, MV_COUNT };
enum ColorType : uint8_t { CO_OFF, CO_RAINBOW, CO_STEPS, CO_RANDOM, CO_SWAP, CO_COUNT };
enum DimType   : uint8_t { DI_OFF, DI_CHASE, DI_PULSE, DI_WAVE, DI_COUNT };
// Order of the fixtures in an effect: one after another; from the middle outwards, where the second half moves in mirror
// image; odd and even ones; in pairs (1-2, 3-4...)
enum Order : uint8_t { OR_ROW, OR_MIRROR, OR_ODD, OR_PAIRS, OR_COUNT };
// "phase" = delay between the fixtures in degrees of a cycle: 0 = together, 360 = spread evenly over a whole cycle. "rev" = backwards
struct MoveFx  { uint8_t type = MV_OFF; uint8_t size = 30; uint8_t beats = 8; Mask mask = 0; uint16_t phase = 0; bool rev = false; uint8_t order = OR_ROW; };
struct LightFx { uint8_t type = 0; uint8_t beats = 4; Mask mask = 0; uint16_t phase = 0; bool rev = false; uint8_t order = OR_ROW; };
struct Fx      {                // three layers that run independently: movement, color, brightness
  MoveFx m; LightFx c, d;
  uint32_t c1 = 0xFF0000, c2 = 0x0000FF;   // the two colors of CO_SWAP
  Fx() { c.phase = 360; }
};

// Palette: a part of the light. Position: per fixture; color: the same for every fixture; the others: the values of
// these channels, per fixture, and a fixture that has none of its own uses those of one with the same channel types.
struct PalPos  { bool set; uint16_t pan, tilt; };     // 16-bit values
#define PALCOLS 7
static const char *PAL_TYPES[PALCOLS] = { "red", "green", "blue", "white", "amber", "uv", "color" };
enum PalPart : uint8_t { PP_POS, PP_COL, PP_GOBO, PP_FOCUS, PP_PRISM, PP_EXTRA, PARTS, PP_NONE = 255 };
static const char *PART_KEYS[PARTS] = { "pos", "color", "gobo", "focus", "prism", "extra" };
struct Palette { String id; uint8_t part; std::vector<PalPos> pos; int16_t col[PALCOLS]; std::vector<std::vector<uint8_t>> val; };   // col: -1 = not stored
struct PalRef  { uint8_t fix, part; String id; };

struct Scene   {
  String id; String name;
  std::vector<int16_t> v;      // -1 = not stored (use default), -2 = end of fixture
  std::vector<PalRef> pr;      // the palettes it was made with; they override v
  bool hasFx = false; Fx fx;   // scenes saved before 1.9 have no effects stored: they leave the running ones alone
};
struct Step    { String sceneId; uint32_t fade; uint32_t hold; bool go; };   // go: waits for the GO button instead of the hold time
struct Show    { String id; String name; bool loop; std::vector<Step> steps; };

enum PadKind : uint8_t { PAD_SCENE, PAD_SHOW, PAD_MOVE, PAD_COLOR, PAD_DIM, PAD_PALETTE };
struct Pad     {
  String id; PadKind kind;
  String ref;                  // scene, show or palette id
  Mask mask;                   // palette: fixtures, 0 = all
  bool hold;                   // true: works only while held down
  uint32_t fade;               // scene, palette: fade time in ms
  Fx fx;                       // effect: only the layer of this kind is used; mask 0 = every fixture that can do it
};

// Fader. Scene: adds the light of the scene to what is on, the brighter one wins (HTP). Otherwise: dims the fixtures of "mask" (0 = all)
struct Sub     { String id; bool scene; String ref; Mask mask; uint8_t level; std::vector<uint8_t> v; };   // v: the scene's values, empty = there is no such scene

#define LAST_STATE "@last"
struct Config {
  std::vector<Fixture> fx;
  uint16_t total = 0;          // total channel count (length of the flat val[] array)
  String autoplay;             // show to start on power-up, or LAST_STATE
  bool artnet = false;
  uint16_t artnetUni = 0;
  bool sacn = false;
  uint16_t sacnUni = 1;
  String apSsid = "BeamPad";
  String apPass = "beampad123";
  String staSsid, staPass;
  String host = "beampad";
  bool led = true;             // status LED
} cfg;

std::vector<Scene> scenes;
std::vector<Show> shows;
std::vector<Pad> pads;
std::vector<Palette> pals;
std::vector<Sub> subs;
String rawConfig, rawScenes = "[]", rawShows = "[]", rawPads = "[]", rawPals = "[]", rawSubs = "[]";
String rawGroups = "[]";       // fixture groups: only used by the web UI, stored here for every phone
uint32_t dataRev = 0;          // changes with every save, so each phone notices what another one saved

// ---------------------------------------------------------------- Live state
SemaphoreHandle_t mtx;
uint8_t val[MAXV];             // all fixtures' channel values back to back (fixture.off + channel)
float   fadeFrom[MAXV];
uint8_t fadeTo[MAXV];
bool    chFade[MAXV];
bool    chLight[MAXV];             // light-emitting channel (dimmer, colors, laser) – blackout zeroes only these
uint8_t chDef[MAXV];
uint8_t chHi[MAXV];              // value for Highlight: open white, everything else at its default
bool    chHead[MAXV];              // moves the head (pan, tilt, movement speed) – held pads leave these alone
enum Kind : uint8_t { K_OTHER, K_DIMMER, K_RED, K_GREEN, K_BLUE, K_COLOR, K_LASER };   // K_COLOR: white, amber, UV
uint8_t chKind[MAXV];
struct FixInfo { int16_t pan, panFine, tilt, tiltFine; bool hasDimmer, hasRgb, hasLight; } fixInfo[MAXFIX];   // -1 = no such channel
uint32_t fadeStart = 0, fadeLen = 0;
bool fading = false;
bool blackout = false;

Fx fxBase;                     // the effects that were set
Fx fx;                         // the effects that run now: fxBase, changed by a held pad
uint8_t masterDim = 100;       // percent
uint16_t masterSpeed = 100;    // percent, scales the engine clock: effects, fades and shows
float bpm = 120;
uint32_t bpmSaveAt = 0;        // when to write the changed tempo to flash (0 = nothing to save)
uint32_t engMs = 0;            // engine clock: like millis(), but runs at masterSpeed
double beatPos = 0;            // beats since boot; whole numbers are "on the beat"
double movePhase = 0;          // 0..2 (two rounds, as the circle turns back after each); kept separately so that changing the speed does not make the head jump
uint32_t moveRound = 1;         // whole rounds of movePhase so far; 0 = no spots chosen yet
struct Off { float x, y; };
struct Roam { uint32_t round; Off from, to; } roam[MAXFIX];   // random movement: the two spots (-1..1 around the center) of this round
struct Hue { uint32_t step; float hue; } rndHue[MAXFIX];               // random colors: the color of this step
Off mvNow[MAXFIX], mvFrom[MAXFIX];   // pan/tilt offset now / when the movement effect was last changed
uint32_t mvChanged[MAXFIX];
bool mvPolar[MAXFIX];          // circle/eight is drawn around the pan axis
bool mvNeg[MAXFIX];            // the center is on the negative side of the tilt range
#define MV_BLEND 800           // ms to glide into, out of or between movement effects

int playIdx = -1;              // running show (-1 = none)
int stepIdx = 0;
bool inHold = false;
bool allGo = false;            // started with its GO button: every step waits, whatever the show says
bool laserLock = false;        // after a restart with the last state: no laser until someone uses the controls
uint32_t phaseStart = 0;

uint8_t chPart[MAXV];          // which kind of palette sets this channel
String palRef[PARTS][MAXFIX];  // the palettes each fixture is on now ("" = none, or changed since)
Mask hlMask = 0;               // Highlight: these fixtures are white, all the others are dark (0 = off)
bool hlHome = false;           // Locate: they also point to the middle, until someone moves them
String curScene;               // the scene that is on now ("" = none, or the light was changed since)
struct Held { uint32_t client; String pad; uint32_t seen; };
std::vector<Held> held;        // pads held down now; the last one is active
int flashPad = -1;             // index of the active held pad (-1 = none)
uint8_t flashVal[MAXV];        // its channel values, if it is a scene
#define HOLD_TIMEOUT 1500      // ms: the phone repeats "down" while a pad is held; if it goes silent, the pad is released

uint8_t dmxOut[513];           // [0] = start code, [1..512] = channels
uint8_t artBuf[512];           // input from the network (Art-Net or sACN)
volatile uint32_t artLast = 0;
enum NetIn : uint8_t { IN_NONE, IN_ARTNET, IN_SACN };
volatile uint8_t netIn = IN_NONE;   // which one is heard now; the other one has to wait until it stops
volatile bool stateDirty = true;
bool lastDirty = true;         // something may have changed since the last look at the state to keep
volatile bool needRestart = false;
volatile uint32_t restartAt = 0;
float chipTemp = NAN, chipTempMax = NAN;   // °C inside the chip: now / highest since the start (NAN = no reading)
volatile uint32_t dmxFrames = 0;    // DMX frames sent since the start
volatile float dmxRate = 0;         // DMX frames per second
volatile bool otaRunning = false;   // DMX output pauses while the flash is being written

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
WiFiUDP udp, sacnUdp;

static inline void lock()   { xSemaphoreTake(mtx, portMAX_DELAY); }
static inline void unlock() { xSemaphoreGive(mtx); }

void restartIn(uint32_t ms) { restartAt = millis() + ms; needRestart = true; }   // in this order: loop() runs on the other core
bool artActive() { return (cfg.artnet || cfg.sacn) && artLast; }                 // netPoll() clears artLast when the data stops

// ---------------------------------------------------------------- Default fixture ("super mini moving head", 13 channels, per its manual)
const char *DEFAULT_CONFIG = R"JSON({
 "ver":3,
 "fixtures":[{"name":"Fixture 1","start":1,"channels":[
  {"name":"Pan (X)","type":"pan","def":128,"fade":true},
  {"name":"Tilt (Y)","type":"tilt","def":128,"fade":true},
  {"name":"Movement speed","type":"speed","def":128,"fade":false},
  {"name":"Dimmer","type":"dimmer","def":0,"fade":true},
  {"name":"Strobe","type":"strobe","def":0,"fade":false},
  {"name":"Red","type":"red","def":0,"fade":true},
  {"name":"Green","type":"green","def":0,"fade":true},
  {"name":"Blue","type":"blue","def":0,"fade":true},
  {"name":"White","type":"white","def":0,"fade":true},
  {"name":"Green laser","type":"laser","def":0,"fade":false},
  {"name":"Light ring effect","type":"generic","def":0,"fade":false},
  {"name":"Light ring speed","type":"generic","def":128,"fade":false},
  {"name":"Macro / mode","type":"function","def":0,"fade":false}
 ]}],
 "autoplay":"",
 "artnet":false,"artnetUni":0,"sacn":false,"sacnUni":1,
 "apSsid":"BeamPad","apPass":"beampad123",
 "staSsid":"","staPass":"",
 "host":"beampad"
})JSON";

// ---------------------------------------------------------------- Files
String readFile(const char *path, const String &dflt) {
  File f = LittleFS.open(path, "r");
  if (!f) return dflt;
  String s = f.readString();
  f.close();
  return s.length() ? s : dflt;
}

bool writeFile(const char *path, const String &s) {
  String tmp = String(path) + ".tmp";
  File f = LittleFS.open(tmp, "w");
  if (!f) return false;
  f.print(s);
  f.close();
  f = LittleFS.open(tmp, "r");            // on a full flash the write can fail as late as in close()
  size_t n = f ? f.size() : 0;
  if (f) f.close();
  if (n != s.length()) { LittleFS.remove(tmp); return false; }
  return LittleFS.rename(tmp, path);      // replaces the old file in one step, so a power cut never leaves us without one
}

uint32_t checksum(const String &s) {      // FNV-1a
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < s.length(); i++) h = (h ^ (uint8_t)s[i]) * 16777619u;
  return h ? h : 1;
}

// ---------------------------------------------------------------- JSON -> structs
bool parseConfig(const String &s, Config &c) {
  // "types" (the user's own fixture types) is only used by the web UI: skip it here to save RAM
  JsonDocument d, filter;
  filter["*"] = true;
  filter["types"] = false;
  if (deserializeJson(d, s, DeserializationOption::Filter(filter))) return false;
  if (!d["fixtures"].is<JsonArray>()) return false;
  c.fx.clear();
  c.total = 0;
  for (JsonObject f : d["fixtures"].as<JsonArray>()) {
    if (c.fx.size() >= MAXFIX) break;
    Fixture fx;
    fx.name = (const char *)(f["name"] | "");
    fx.start = constrain((int)(f["start"] | 1), 1, 512);
    fx.panDeg = constrain((int)(f["panDeg"] | 450), 90, 720);     // defaults: the 13-channel mini moving head
    fx.tiltDeg = constrain((int)(f["tiltDeg"] | 180), 90, 360);
    fx.panInv = f["panInv"] | false;
    fx.tiltInv = f["tiltInv"] | false;
    fx.panMin = constrain((int)(f["panMin"] | 0), 0, 255);
    fx.panMax = constrain((int)(f["panMax"] | 255), (int)fx.panMin, 255);
    fx.tiltMin = constrain((int)(f["tiltMin"] | 0), 0, 255);
    fx.tiltMax = constrain((int)(f["tiltMax"] | 255), (int)fx.tiltMin, 255);
    for (JsonObject o : f["channels"].as<JsonArray>()) {
      if (fx.ch.size() >= MAXCH || c.total + fx.ch.size() >= MAXV) break;
      fx.ch.push_back({ String((const char *)(o["name"] | "")), String((const char *)(o["type"] | "generic")),
                        (uint8_t)constrain((int)(o["def"] | 0), 0, 255), (bool)(o["fade"] | true),
                        (int16_t)constrain((int)(o["hi"] | -1), -1, 255) });
    }
    if (fx.ch.empty()) continue;
    String types;
    for (auto &x : fx.ch) { types += x.type; types += ","; }
    fx.model = checksum(types);
    fx.off = c.total;
    c.total += fx.ch.size();
    c.fx.push_back(fx);
  }
  if (c.fx.empty()) return false;
  c.led       = d["led"] | true;
  c.autoplay  = (const char *)(d["autoplay"] | "");
  c.artnet    = d["artnet"] | false;
  c.artnetUni = constrain((int)(d["artnetUni"] | 0), 0, 32767);
  c.sacn      = d["sacn"] | false;
  c.sacnUni   = constrain((int)(d["sacnUni"] | 1), 1, 63999);
  c.apSsid    = (const char *)(d["apSsid"] | "BeamPad");
  c.apPass    = (const char *)(d["apPass"] | "beampad123");
  c.staSsid   = (const char *)(d["staSsid"] | "");
  c.staPass   = (const char *)(d["staPass"] | "");
  c.host      = (const char *)(d["host"] | "beampad");
  // With values outside the WiFi limits the access point would not start, and nobody could get in to correct them
  if (c.apSsid.isEmpty() || c.apSsid.length() > 32) c.apSsid = "BeamPad";
  if ((c.apPass.length() > 0 && c.apPass.length() < 8) || c.apPass.length() > 63) c.apPass = "beampad123";
  if (c.staSsid.length() > 32) c.staSsid = "";
  String h;                               // only what is valid in http://NAME.local
  for (size_t i = 0; i < c.host.length() && h.length() < 32; i++) if (isalnum((unsigned char)c.host[i]) || (c.host[i] == '-' && h.length())) h += c.host[i];
  c.host = h.length() ? h : String("beampad");
  return true;
}

// Reads {"m":{"t":type,"s":size,"b":beats,"f":mask,"p":phase,"r":reversed,"w":order},"c":{"t":..,"c1":color,"c2":color,..},"d":{..}};
// m = movement, c = color, d = brightness; missing keys keep their value
void readFx(JsonVariantConst j, Fx &f) {
  JsonVariantConst m = j["m"];
  f.m.type  = constrain((int)(m["t"] | (int)f.m.type), 0, MV_COUNT - 1);
  f.m.size  = constrain((int)(m["s"] | (int)f.m.size), 0, 100);
  f.m.beats = constrain((int)(m["b"] | (int)f.m.beats), 1, 64);
  f.m.mask  = m["f"] | f.m.mask;
  f.m.phase = constrain((int)(m["p"] | (int)f.m.phase), 0, 360);
  f.m.rev   = m["r"] | f.m.rev;
  f.m.order = constrain((int)(m["w"] | (int)f.m.order), 0, OR_COUNT - 1);
  auto light = [](JsonVariantConst x, LightFx &l, int count) {
    l.type  = constrain((int)(x["t"] | (int)l.type), 0, count - 1);
    l.beats = constrain((int)(x["b"] | (int)l.beats), 1, 64);
    l.mask  = x["f"] | l.mask;
    l.phase = constrain((int)(x["p"] | (int)l.phase), 0, 360);
    l.rev   = x["r"] | l.rev;
    l.order = constrain((int)(x["w"] | (int)l.order), 0, OR_COUNT - 1);
  };
  light(j["c"], f.c, CO_COUNT);
  light(j["d"], f.d, DI_COUNT);
  f.c1 = (uint32_t)(j["c"]["c1"] | (long)f.c1) & 0xFFFFFF;
  f.c2 = (uint32_t)(j["c"]["c2"] | (long)f.c2) & 0xFFFFFF;
}

void writeFx(JsonObject o, const Fx &f) {
  JsonObject m = o["m"].to<JsonObject>();
  m["t"] = f.m.type; m["s"] = f.m.size; m["b"] = f.m.beats; m["f"] = f.m.mask; m["p"] = f.m.phase; m["r"] = f.m.rev; m["w"] = f.m.order;
  auto light = [](JsonObject x, const LightFx &l) { x["t"] = l.type; x["b"] = l.beats; x["f"] = l.mask; x["p"] = l.phase; x["r"] = l.rev; x["w"] = l.order; };
  JsonObject c = o["c"].to<JsonObject>();
  light(c, f.c);
  c["c1"] = f.c1; c["c2"] = f.c2;
  light(o["d"].to<JsonObject>(), f.d);
}

// The palettes in use, per fixture: [[position, color, gobo, ...], ...]; trailing empty ones are left out
void readRefs(JsonArrayConst a, std::vector<PalRef> &out) {
  uint8_t k = 0;
  for (JsonVariantConst q : a) {
    if (k >= MAXFIX) break;
    for (uint8_t j = 0; j < PARTS; j++) {
      const char *id = q[j] | "";
      if (*id) out.push_back({ k, j, String(id) });
    }
    k++;
  }
}

bool parseScenes(const String &s, std::vector<Scene> &out) {
  JsonDocument d;
  if (deserializeJson(d, s) || !d.is<JsonArray>()) return false;
  out.clear();
  for (JsonObject o : d.as<JsonArray>()) {
    Scene sc;
    sc.id = (const char *)(o["id"] | "");
    sc.name = (const char *)(o["name"] | "");
    // v: one array per fixture, e.g. [[128,0,...],[...]]
    for (JsonVariant fv : o["v"].as<JsonArray>()) {
      for (JsonVariant x : fv.as<JsonArray>()) if (sc.v.size() < MAXV * 2) sc.v.push_back(x.isNull() ? -1 : constrain(x.as<int>(), 0, 255));
      sc.v.push_back(-2);   // end-of-fixture marker
    }
    readRefs(o["pr"], sc.pr);
    if (o["fx"].is<JsonObject>()) { sc.hasFx = true; readFx(o["fx"], sc.fx); }
    if (sc.id.length()) out.push_back(sc);
  }
  return true;
}

bool parseShows(const String &s, std::vector<Show> &out) {
  JsonDocument d;
  if (deserializeJson(d, s) || !d.is<JsonArray>()) return false;
  out.clear();
  for (JsonObject o : d.as<JsonArray>()) {
    Show sh;
    sh.id = (const char *)(o["id"] | "");
    sh.name = (const char *)(o["name"] | "");
    sh.loop = o["loop"] | true;
    for (JsonObject st : o["steps"].as<JsonArray>()) {
      sh.steps.push_back({ String((const char *)(st["scene"] | "")),
                           (uint32_t)constrain((long)(st["fade"] | 1000L), 0L, 3600000L),
                           (uint32_t)constrain((long)(st["hold"] | 2000L), 0L, 3600000L), (bool)(st["go"] | false) });
    }
    if (sh.id.length()) out.push_back(sh);
  }
  return true;
}

bool parsePads(const String &s, std::vector<Pad> &out) {
  JsonDocument d;
  if (deserializeJson(d, s) || !d.is<JsonArray>()) return false;
  out.clear();
  for (JsonObject o : d.as<JsonArray>()) {
    if (out.size() >= MAXPADS) break;
    Pad p;
    p.id = (const char *)(o["id"] | "");
    String k = (const char *)(o["k"] | "");
    p.kind = k == "show" ? PAD_SHOW : k == "move" ? PAD_MOVE : k == "color" ? PAD_COLOR : k == "dim" ? PAD_DIM : k == "pal" ? PAD_PALETTE : PAD_SCENE;
    p.mask = o["f"] | (Mask)0;
    p.ref = (const char *)(o["ref"] | "");
    p.hold = (o["hold"] | false) && p.kind != PAD_SHOW;
    p.fade = constrain((long)(o["fade"] | 0L), 0L, 60000L);
    readFx(o["fx"], p.fx);
    if (p.id.length()) out.push_back(p);
  }
  return true;
}

// Position: {"k":"pos","v":[[pan,tilt],null,...]} per fixture, 16 bits; color: {"k":"color","v":{"red":255,...}}
// The others, such as {"k":"gobo","v":[[12,0],null,...]}: per fixture, the values of its channels of this kind, in their order
bool parsePals(const String &s, std::vector<Palette> &out) {
  JsonDocument d;
  if (deserializeJson(d, s) || !d.is<JsonArray>()) return false;
  out.clear();
  for (JsonObject o : d.as<JsonArray>()) {
    if (out.size() >= MAXPALS) break;
    Palette p;
    p.id = (const char *)(o["id"] | "");
    String k = (const char *)(o["k"] | "");
    p.part = PP_POS;
    for (uint8_t j = 0; j < PARTS; j++) if (k == PART_KEYS[j]) p.part = j;
    if (p.part == PP_COL) {
      for (int i = 0; i < PALCOLS; i++) p.col[i] = constrain((int)(o["v"][PAL_TYPES[i]] | -1), -1, 255);
    } else if (p.part == PP_POS) {
      for (JsonVariant x : o["v"].as<JsonArray>()) {
        if (p.pos.size() >= MAXFIX) break;
        p.pos.push_back({ x.is<JsonArray>(), (uint16_t)constrain((int)(x[0] | 0), 0, 65535), (uint16_t)constrain((int)(x[1] | 0), 0, 65535) });
      }
    } else {
      for (JsonVariant x : o["v"].as<JsonArray>()) {
        if (p.val.size() >= MAXFIX) break;
        p.val.emplace_back();
        for (JsonVariant y : x.as<JsonArray>()) if (p.val.back().size() < MAXCH) p.val.back().push_back(constrain((int)(y | 0), 0, 255));
      }
    }
    if (p.id.length()) out.push_back(p);
  }
  return true;
}

// [{"id":"..","k":"scene","ref":scene id}, {"id":"..","k":"group","f":fixture mask, 0 = all}]
bool parseSubs(const String &s, std::vector<Sub> &out) {
  JsonDocument d;
  if (deserializeJson(d, s) || !d.is<JsonArray>()) return false;
  out.clear();
  for (JsonObject o : d.as<JsonArray>()) {
    if (out.size() >= MAXSUBS) break;
    Sub u;
    u.id = (const char *)(o["id"] | "");
    u.scene = String((const char *)(o["k"] | "")) != "group";
    u.ref = (const char *)(o["ref"] | "");
    u.mask = o["f"] | (Mask)0;
    u.level = u.scene ? 0 : 255;
    if (u.id.length()) out.push_back(u);
  }
  return true;
}

bool isJsonArray(const String &s) {
  JsonDocument d;
  return !deserializeJson(d, s) && d.is<JsonArray>();
}

int findPal(const String &id)   { for (size_t i = 0; i < pals.size(); i++)   if (pals[i].id == id)   return i; return -1; }
int findPad(const String &id)   { for (size_t i = 0; i < pads.size(); i++)   if (pads[i].id == id)   return i; return -1; }
int findScene(const String &id) { for (size_t i = 0; i < scenes.size(); i++) if (scenes[i].id == id) return i; return -1; }
int findShow(const String &id)  { for (size_t i = 0; i < shows.size(); i++)  if (shows[i].id == id)  return i; return -1; }

// ---------------------------------------------------------------- Fades / playback (call with mtx held)
Kind kindOf(const String &t) {
  if (t == "dimmer") return K_DIMMER;
  if (t == "red") return K_RED;
  if (t == "green") return K_GREEN;
  if (t == "blue") return K_BLUE;
  if (t == "white" || t == "amber" || t == "uv") return K_COLOR;
  if (t == "laser") return K_LASER;
  return K_OTHER;
}

uint8_t partOf(const String &t) {
  if (t.startsWith("pan") || t.startsWith("tilt")) return PP_POS;
  for (auto x : PAL_TYPES) if (t == x) return PP_COL;
  if (t.startsWith("gobo")) return PP_GOBO;
  if (t == "focus" || t == "zoom" || t == "iris") return PP_FOCUS;
  if (t.startsWith("prism") || t == "frost") return PP_PRISM;
  if (t == "strobe" || t == "function" || t == "generic") return PP_EXTRA;
  return PP_NONE;              // dimmer, laser, movement speed
}

void rebuildChannelTables() {
  for (size_t k = 0; k < cfg.fx.size(); k++) {
    Fixture &f = cfg.fx[k];
    FixInfo &n = fixInfo[k];
    n = { -1, -1, -1, -1, false, false, false };
    bool r = false, g = false, b = false;
    for (size_t i = 0; i < f.ch.size(); i++) {
      const String &t = f.ch[i].type;
      chFade[f.off + i] = f.ch[i].fade;
      chDef[f.off + i] = f.ch[i].def;
      Kind kd = kindOf(t);
      chKind[f.off + i] = kd;
      chHi[f.off + i] = kd == K_LASER ? 0 : f.ch[i].hi >= 0 ? f.ch[i].hi : (kd >= K_DIMMER && kd <= K_BLUE) || t == "white" ? 255 : kd == K_COLOR ? 0 : f.ch[i].def;
      chLight[f.off + i] = kd != K_OTHER;
      chHead[f.off + i] = t.startsWith("pan") || t.startsWith("tilt") || t == "speed";
      chPart[f.off + i] = partOf(t);
      r |= kd == K_RED; g |= kd == K_GREEN; b |= kd == K_BLUE;
      n.hasDimmer |= kd == K_DIMMER;
      n.hasLight |= kd != K_OTHER && kd != K_LASER;
      int16_t *slot = t == "pan" ? &n.pan : t == "panfine" ? &n.panFine : t == "tilt" ? &n.tilt : t == "tiltfine" ? &n.tiltFine : nullptr;
      if (slot && *slot < 0) *slot = f.off + i;
    }
    n.hasRgb = r && g && b;
  }
}

void startFade(const uint8_t *target, uint32_t ms) {
  for (size_t i = 0; i < cfg.total; i++) {
    fadeFrom[i] = val[i];
    fadeTo[i] = target[i];
    if (!chFade[i] || ms == 0) val[i] = target[i];   // non-fading channels jump immediately
  }
  fadeStart = engMs;
  fadeLen = ms;
  fading = ms > 0;
  stateDirty = true;
}

void stopShow() { playIdx = -1; }

// ---------------------------------------------------------------- Palettes (call with mtx held)
// The values of a gobo, focus, prism or other palette for fixture k: its own, or those of a fixture with the same channel
// types. nullptr = there are none.
const std::vector<uint8_t> *palVals(const Palette &p, size_t k) {
  size_t n = 0;
  for (size_t c = cfg.fx[k].off, e = c + cfg.fx[k].ch.size(); c < e; c++) n += chPart[c] == p.part;
  if (!n) return nullptr;
  if (k < p.val.size() && p.val[k].size() == n) return &p.val[k];
  for (size_t j = 0; j < p.val.size() && j < cfg.fx.size(); j++)
    if (cfg.fx[j].model == cfg.fx[k].model && p.val[j].size() == n) return &p.val[j];
  return nullptr;
}

// Fixtures among "want" (0 = all) that the palette can set
Mask palMask(const Palette &p, Mask want) {
  Mask m = 0;
  for (size_t k = 0; k < cfg.fx.size(); k++) {
    if (want && !(want >> k & 1)) continue;
    if (p.part == PP_COL) {
      for (size_t c = cfg.fx[k].off, e = c + cfg.fx[k].ch.size(); c < e; c++) if (chPart[c] == PP_COL) m |= fbit(k);
    } else if (p.part == PP_POS) {
      if (k < p.pos.size() && p.pos[k].set && fixInfo[k].pan >= 0 && fixInfo[k].tilt >= 0) m |= fbit(k);
    } else if (palVals(p, k)) m |= fbit(k);
  }
  return m;
}

// Writes the palette into the channel values of fixture k (which must be in palMask)
void palValues(const Palette &p, size_t k, uint8_t *t) {
  if (p.part > PP_COL) {
    const std::vector<uint8_t> &v = *palVals(p, k);
    size_t n = 0;
    for (size_t c = cfg.fx[k].off, e = c + cfg.fx[k].ch.size(); c < e; c++) if (chPart[c] == p.part) t[c] = v[n++];
    return;
  }
  if (p.part == PP_POS) {
    const FixInfo &i = fixInfo[k];
    t[i.pan] = p.pos[k].pan >> 8;
    t[i.tilt] = p.pos[k].tilt >> 8;
    if (i.panFine >= 0) t[i.panFine] = p.pos[k].pan & 255;
    if (i.tiltFine >= 0) t[i.tiltFine] = p.pos[k].tilt & 255;
    return;
  }
  const Fixture &f = cfg.fx[k];
  bool white = false;
  for (auto &c : f.ch) white |= c.type == "white";
  int add = white ? 0 : max<int>(p.col[3], 0);          // no white LED: mix the white from red, green and blue
  for (size_t c = 0; c < f.ch.size(); c++)
    for (int j = 0; j < PALCOLS; j++)
      if (f.ch[c].type == PAL_TYPES[j]) {
        if (j == PALCOLS - 1) { if (p.col[j] >= 0) t[f.off + c] = p.col[j]; }   // color wheel: only if it was stored
        else t[f.off + c] = min(255, max<int>(p.col[j], 0) + (j < 3 ? add : 0));
      }
}

// A color needs some light: raises a zero dimmer
void dimmerUp(uint8_t *t, Mask mask) {
  for (size_t k = 0; k < cfg.fx.size(); k++)
    if (mask >> k & 1)
      for (size_t c = cfg.fx[k].off, e = c + cfg.fx[k].ch.size(); c < e; c++) if (chKind[c] == K_DIMMER && !t[c]) t[c] = 255;
}

// Ends a color effect that would hide a color palette
void unhide(const Palette &p, Mask mask, Fx &f) {
  if (p.part == PP_COL && (f.c.mask & mask)) f.c.type = CO_OFF;
}

void clearRefs() { for (auto &p : palRef) for (auto &x : p) x = ""; }

// Fixtures a pad's effect runs on
Mask padMask(const Pad &p) {
  Mask want = p.kind == PAD_MOVE ? p.fx.m.mask : p.kind == PAD_COLOR ? p.fx.c.mask : p.fx.d.mask, can = 0;
  for (size_t k = 0; k < cfg.fx.size(); k++) {
    const FixInfo &i = fixInfo[k];
    if (want && !(want >> k & 1)) continue;
    if (p.kind == PAD_MOVE ? i.pan >= 0 && i.tilt >= 0 : p.kind == PAD_COLOR ? i.hasRgb : i.hasLight) can |= fbit(k);
  }
  return can;
}

// Puts the pad's effect into f, leaving the other layers as they are
void addPadFx(const Pad &p, Fx &f) {
  if (p.kind == PAD_MOVE) { f.m = p.fx.m; f.m.mask = padMask(p); }
  if (p.kind == PAD_COLOR) { f.c = p.fx.c; f.c.mask = padMask(p); f.c1 = p.fx.c1; f.c2 = p.fx.c2; }
  if (p.kind == PAD_DIM) { f.d = p.fx.d; f.d.mask = padMask(p); }
}

void mvGlideAll() {            // glide from wherever the heads are now
  memcpy(mvFrom, mvNow, sizeof(mvFrom));
  for (auto &c : mvChanged) c = millis();
}

// Works out the running effects from fxBase and the held pad
void refreshFx() {
  Fx n = fxBase;
  if (flashPad >= 0) {
    const Pad &p = pads[flashPad];
    int si = p.kind == PAD_SCENE ? findScene(p.ref) : -1;
    int pi = p.kind == PAD_PALETTE ? findPal(p.ref) : -1;
    if (pi >= 0) unhide(pals[pi], palMask(pals[pi], p.mask), n);
    if (si >= 0) {                         // color and brightness effects would hide the held scene
      MoveFx m = n.m;
      n = scenes[si].hasFx ? scenes[si].fx : Fx();
      n.m = m;
    }
    addPadFx(p, n);
  }
  if (n.m.type != fx.m.type || n.m.mask != fx.m.mask || n.m.phase != fx.m.phase || n.m.rev != fx.m.rev || n.m.order != fx.m.order) mvGlideAll();
  fx = n;
  stateDirty = true;
}

void setFx(const Fx &n) { fxBase = n; refreshFx(); }

void stopFx() { Fx n = fxBase; n.m.type = MV_OFF; n.c.type = CO_OFF; n.d.type = DI_OFF; setFx(n); }

// Scene -> flat values. Maps the scene's per-fixture arrays onto the current fixtures;
// anything missing (e.g. a fixture added later) gets its default value.
void sceneValues(int si, uint8_t *t) {
  for (size_t i = 0; i < cfg.total; i++) t[i] = chDef[i];
  const std::vector<int16_t> &v = scenes[si].v;
  size_t fi = 0, ci = 0;
  for (int16_t x : v) {
    if (x == -2) { fi++; ci = 0; continue; }
    if (fi < cfg.fx.size() && ci < cfg.fx[fi].ch.size() && x >= 0) t[cfg.fx[fi].off + ci] = x;
    ci++;
  }
  for (auto &r : scenes[si].pr) {
    int pi = r.fix < cfg.fx.size() ? findPal(r.id) : -1;
    if (pi >= 0 && (palMask(pals[pi], fbit(r.fix)))) palValues(pals[pi], r.fix, t);
  }
}

void startScene(int si, uint32_t ms) {
  static uint8_t t[MAXV];
  sceneValues(si, t);
  const Scene &sc = scenes[si];
  clearRefs();
  for (auto &r : sc.pr) if (findPal(r.id) >= 0) palRef[r.part][r.fix] = r.id;
  startFade(t, ms);
  if (scenes[si].hasFx) setFx(scenes[si].fx);
}

void beginStep() {
  Show &sh = shows[playIdx];
  if (sh.steps.empty()) { stopShow(); return; }
  Step &st = sh.steps[stepIdx];
  int si = findScene(st.sceneId);
  if (si >= 0) startScene(si, st.fade);
  inHold = false;
  phaseStart = engMs;
  stateDirty = true;
}

// Steps whose scene was deleted are left out
bool stepOk(const Show &sh, int i) { return findScene(sh.steps[i].sceneId) >= 0; }

void playShow(int idx, int step = 0, bool go = false) {
  if (idx < 0 || idx >= (int)shows.size()) return;
  const Show &sh = shows[idx];
  int n = sh.steps.size(), i = step >= 0 && step < n ? step : 0, tries = 0;
  while (tries < n && !stepOk(sh, i)) { i = (i + 1) % n; tries++; }
  if (tries >= n) return;                 // nothing in it that could be played: leave the light as it is
  playIdx = idx;
  stepIdx = i;
  allGo = go;
  curScene = "";
  beginStep();
}

void nextStep() {
  Show &sh = shows[playIdx];
  int n = sh.steps.size(), i = stepIdx;
  for (int tries = 0; tries < n; tries++) {
    if (++i >= n) { if (!sh.loop) break; i = 0; }
    if (stepOk(sh, i)) { stepIdx = i; beginStep(); return; }
  }
  stopShow();
  stateDirty = true;
}

// GO and Back buttons. A second press within 0.3 s is taken for an accidental double tap.
void cueStep(bool back) {
  static uint32_t last = 0;
  if (playIdx < 0 || (last && millis() - last < 300)) return;
  int i = stepIdx - 1;
  while (back && i >= 0 && !stepOk(shows[playIdx], i)) i--;
  if (back && i < 0) return;
  last = millis();
  if (!back) return nextStep();
  stepIdx = i;
  beginStep();
}

bool hasGo(const Show &sh) { for (auto &st : sh.steps) if (st.go) return true; return false; }

// Advances the engine clock, the beat and the effects by the real time since the last call
void clockTick() {
  static uint32_t last = millis();
  static float rest = 0;
  uint32_t real = millis();
  float dt = (real - last) * (masterSpeed / 100.0f);
  last = real;
  double beats = dt * bpm / 60000.0;
  beatPos += beats;
  double was = floor(movePhase);
  movePhase += beats / fx.m.beats;
  moveRound += (uint32_t)(floor(movePhase) - was);
  movePhase -= 2 * floor(movePhase / 2);
  rest += dt;
  uint32_t whole = (uint32_t)rest;
  rest -= whole;
  engMs += whole;
}

void engineTick() {
  clockTick();
  uint32_t now = engMs;
  if (fading) {
    float t = fadeLen ? (float)(now - fadeStart) / fadeLen : 1.0f;
    if (t >= 1.0f) { t = 1.0f; fading = false; }
    for (size_t i = 0; i < cfg.total; i++)
      if (chFade[i]) val[i] = (uint8_t)lroundf(fadeFrom[i] + (fadeTo[i] - fadeFrom[i]) * t);
    stateDirty = true;
  }
  if (playIdx >= 0) {
    Step &st = shows[playIdx].steps[stepIdx];
    if (!inHold && now - phaseStart >= st.fade) { inHold = true; phaseStart = now; }
    else if (inHold && !st.go && !allGo && now - phaseStart >= st.hold) nextStep();
  }
}

// ---------------------------------------------------------------- Pads (call with mtx held)
// Color and brightness effects need some light: raises a zero dimmer, and starts from white if no color is set
void lightUp(uint8_t *v, Mask mask) {
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    if (!(mask >> f & 1)) continue;
    size_t a = cfg.fx[f].off, e = a + cfg.fx[f].ch.size();
    bool colors = false, lit = false, white = false;
    for (size_t c = a; c < e; c++) {
      if (chKind[c] == K_DIMMER && !v[c]) v[c] = 255;
      if (chKind[c] >= K_RED && chKind[c] <= K_COLOR) { colors = true; lit |= v[c] > 0; }
      white |= cfg.fx[f].ch[c - a].type == "white";
    }
    if (!colors || lit) continue;
    for (size_t c = a; c < e; c++)
      if (white ? cfg.fx[f].ch[c - a].type == "white" : chKind[c] >= K_RED && chKind[c] <= K_BLUE) v[c] = 255;
  }
}

// Sets only a part of the light; everything else, a running fade too, goes on to where it was heading
void startPalette(int pi, Mask want, uint32_t ms) {
  static uint8_t t[MAXV];
  const Palette &p = pals[pi];
  Mask mask = palMask(p, want);
  if (!mask) return;
  stopShow();
  curScene = "";
  memcpy(t, fading ? fadeTo : val, sizeof(t));
  for (size_t k = 0; k < cfg.fx.size(); k++)
    if (mask >> k & 1) { palValues(p, k, t); palRef[p.part][k] = p.id; }
  if (p.part == PP_COL) dimmerUp(t, mask);
  startFade(t, ms);
  Fx n = fxBase;
  unhide(p, mask, n);
  setFx(n);
}

// Fades out the light (the laser too); the head stays where it is
void lightsOff(uint32_t ms) {
  static uint8_t t[MAXV];
  for (size_t i = 0; i < cfg.total; i++) t[i] = chLight[i] ? 0 : val[i];
  stopShow(); stopFx();
  curScene = "";
  for (auto &x : palRef[PP_COL]) x = "";
  startFade(t, ms);
}

bool padLit(size_t i) {
  const Pad &p = pads[i];
  if ((int)i == flashPad) return true;
  if (p.hold) return false;
  if (p.kind == PAD_SCENE) return playIdx < 0 && curScene.length() && curScene == p.ref;
  if (p.kind == PAD_SHOW) return playIdx >= 0 && shows[playIdx].id == p.ref;
  if (p.kind == PAD_PALETTE) {
    int pi = findPal(p.ref);
    Mask m = pi >= 0 ? palMask(pals[pi], p.mask) : 0;
    for (size_t k = 0; k < MAXFIX; k++) if ((m >> k & 1) && palRef[pals[pi].part][k] != p.ref) return false;
    return m;
  }
  Mask mask = padMask(p);
  if (!mask) return false;
  const MoveFx &m = fxBase.m, &pm = p.fx.m;
  const LightFx &c = p.kind == PAD_COLOR ? fxBase.c : fxBase.d, &pc = p.kind == PAD_COLOR ? p.fx.c : p.fx.d;
  if (p.kind == PAD_MOVE) return m.type != MV_OFF && m.type == pm.type && m.size == pm.size && m.beats == pm.beats && m.phase == pm.phase && m.rev == pm.rev && m.order == pm.order && m.mask == mask;
  if (p.kind == PAD_COLOR && c.type == CO_SWAP && (fxBase.c1 != p.fx.c1 || fxBase.c2 != p.fx.c2)) return false;
  return c.type && c.type == pc.type && c.beats == pc.beats && c.phase == pc.phase && c.rev == pc.rev && c.order == pc.order && c.mask == mask;
}

// Latching pad: the first tap starts it, the next one stops it
void tapPad(int i) {
  const Pad &p = pads[i];
  bool lit = padLit(i);
  if (p.kind == PAD_SCENE || p.kind == PAD_SHOW) {
    if (lit) return lightsOff(p.fade);
    if (p.kind == PAD_SHOW) return playShow(findShow(p.ref));
    int si = findScene(p.ref);
    if (si >= 0) { stopShow(); startScene(si, p.fade); curScene = p.ref; }
    return;
  }
  if (p.kind == PAD_PALETTE) {   // stays until something else is chosen
    int pi = findPal(p.ref);
    if (pi >= 0) startPalette(pi, p.mask, p.fade);
    return;
  }
  Mask mask = padMask(p);
  if (!mask) return;
  Fx n = fxBase;
  addPadFx(p, n);
  if (lit) { if (p.kind == PAD_MOVE) n.m.type = MV_OFF; else (p.kind == PAD_COLOR ? n.c : n.d).type = 0; }
  else if (p.kind != PAD_MOVE && playIdx < 0) {
    lightUp(fading ? fadeTo : val, mask);
    if (fading) for (size_t c = 0; c < cfg.total; c++) if (!chFade[c]) val[c] = fadeTo[c];
  }
  setFx(n);
}

// Switches to the last pad still held, or back to normal
void updateFlash() {
  int i = -1;
  while (!held.empty() && (i = findPad(held.back().pad)) < 0) held.pop_back();
  if (i >= 0 && pads[i].kind == PAD_SCENE) {
    int si = findScene(pads[i].ref);
    if (si >= 0) sceneValues(si, flashVal); else i = -1;
  }
  if (i >= 0 && pads[i].kind == PAD_PALETTE && findPal(pads[i].ref) < 0) i = -1;
  flashPad = i;
  refreshFx();
}

void releasePads() { held.clear(); updateFlash(); }

void holdPad(uint32_t client, const String &id, bool down) {
  for (size_t k = 0; k < held.size(); k++) {
    if (held[k].client != client || held[k].pad != id) continue;
    if (down) { held[k].seen = millis(); return; }
    held.erase(held.begin() + k);
    return updateFlash();
  }
  if (!down || held.size() >= 16) return;
  held.push_back({ client, id, millis() });
  updateFlash();
}

void expireHeld() {
  bool gone = false;
  for (size_t k = held.size(); k-- > 0;)
    if (millis() - held[k].seen > HOLD_TIMEOUT) { held.erase(held.begin() + k); gone = true; }
  if (gone) updateFlash();
}

// Changes the output frame while a pad is held, so the show or scene underneath carries on
void applyFlash(uint8_t *o) {
  if (flashPad < 0) return;
  if (pads[flashPad].kind == PAD_SCENE) { for (size_t i = 0; i < cfg.total; i++) if (!chHead[i]) o[i] = flashVal[i]; }
  else if (pads[flashPad].kind == PAD_COLOR) lightUp(o, fx.c.mask);
  else if (pads[flashPad].kind == PAD_DIM) lightUp(o, fx.d.mask);
  else if (pads[flashPad].kind == PAD_PALETTE) {
    int pi = findPal(pads[flashPad].ref);
    if (pi < 0) return;
    Mask m = palMask(pals[pi], pads[flashPad].mask);
    for (size_t k = 0; k < cfg.fx.size(); k++) if (m >> k & 1) palValues(pals[pi], k, o);
    if (pals[pi].part == PP_COL) dimmerUp(o, m);
  }
}

// The fixtures are about to change to those of c: every lamp keeps its values, found by its address or else by its name.
// New lamps start from the defaults.
void keepValues(const Config &c) {
  static uint8_t old[MAXV];
  memcpy(old, fading ? fadeTo : val, sizeof(old));
  fading = false;
  for (auto &n : c.fx) {
    const Fixture *was = nullptr;
    for (auto &f : cfg.fx) if (f.start == n.start) was = &f;
    if (!was) for (auto &f : cfg.fx) if (f.name == n.name) was = &f;
    for (size_t i = 0; i < n.ch.size(); i++) val[n.off + i] = was && i < was->ch.size() ? old[was->off + i] : n.ch[i].def;
  }
}

void applyDefaults() { startFade(chDef, 0); }

// ---------------------------------------------------------------- Effects (call with mtx held)
// They only change the output frame (o = copy of val[]), so the live values, scenes and fades stay as they are.

// Glide from the current offset to the new one
void mvGlide(size_t k) { mvFrom[k] = mvNow[k]; mvChanged[k] = millis(); }

// The place of the n-th of cnt fixtures in an effect: step i of c steps. Fixtures on the same step do the same thing.
struct Slot { int i, c; bool mirror; };
Slot slotOf(uint8_t order, int n, int cnt) {
  if (order == OR_MIRROR) { int c = (cnt + 1) / 2; return { c - 1 - min(n, cnt - 1 - n), c, n >= c }; }
  if (order == OR_ODD) return { n % 2, 2, false };
  if (order == OR_PAIRS) return { n / 2, (cnt + 1) / 2, false };
  return { n, cnt, false };
}

// Shapes, inside a circle of radius 1. s = 0..1: progress along the outline. The polygons rest for a moment in their
// corners, otherwise the motors would round them off. They start halfway along a side. back: the head turns back there,
// so it has to come to rest, too.
Off shapeAt(uint8_t type, float s, bool back) {
  const float PI2 = 2 * (float)M_PI;
  s -= floorf(s);
  if (type == MV_ELLIPSE) return { cosf(s * PI2), 0.5f * sinf(s * PI2) };
  auto ease = [](float t) { return t * t * (3 - 2 * t); };
  int n = type == MV_TRIANGLE ? 3 : 4;
  float q = s * n + 0.5f;
  int side = (int)q;
  float t = q - side;
  if (back && q < 1) t = 0.5f + 0.5f * ease((q - 0.5f) * 2);
  else if (back && q >= n) t = 0.5f * ease((q - n) * 2);
  else t = ease(t);
  auto corner = [n](int i) { float a = (i - 0.5f) * 2 * (float)M_PI / n; return Off{ cosf(a), sinf(a) }; };
  Off a = corner(side), b = corner(side + 1);
  return { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t };
}

// Pan/tilt offset of fixture k, the n-th of cnt fixtures in the effect. x/y = center (0..1).
// Tilt 0.5 points along the pan axis (straight up when the lamp stands). There pan only spins the beam, so a circle
// drawn with raw pan/tilt values comes out as a figure 8. That is why the shapes use the beam's real direction.
Off moveOffset(size_t k, float x, float y, int n, int cnt) {
  const float DEG = (float)M_PI / 180;
  const Fixture &fixt = cfg.fx[k];
  float P = fixt.panDeg * DEG, T = fixt.tiltDeg * DEG;
  Slot sl = slotOf(fx.m.order, n, cnt);
  float shift = (float)sl.i / sl.c * (fx.m.type == MV_WAVE ? 1 : fx.m.phase / 360.0f);   // the wave always runs along the fixtures
  float side = sl.mirror ? -1 : 1;
  float p = (fx.m.rev ? -movePhase : movePhase) + shift;
  float a = p * 2 * (float)M_PI, size = fx.m.size / 100.0f;

  float c = (y - 0.5f) * T;                    // angle between the beam and the pan axis
  if (fx.m.type == MV_RANDOM) {                // a new random spot in every round, each fixture has its own
    float q = movePhase - floor(movePhase) + shift;
    uint32_t round = moveRound + (uint32_t)q;
    Roam &w = roam[fx.m.order == OR_ROW ? k : (size_t)sl.i];
    if (w.round != round) {
      w.round = round;
      w.from = w.to;
      auto rnd = [] { return esp_random() / 2147483648.0f - 1; };
      for (int i = 0; i < 30; i++) {           // not too close to the last one, so that every move can be seen
        w.to = { rnd(), rnd() };
        if (hypotf(w.to.x - w.from.x, w.to.y - w.from.y) > 0.7f) break;
      }
    }
    // Moves for 3/4 of the round, but at most 6 beats, because slow moves look jerky; then it rests there
    float g = min(1.0f, (q - floorf(q)) / min(0.75f, 6.0f / fx.m.beats));
    g = g * g * (3 - 2 * g);
    float mp = min(size * 90 * DEG / P, 0.5f), mt = min(size * 60 * DEG / T, 0.5f);
    return { constrain(x, mp, 1 - mp) - x + side * mp * (w.from.x + (w.to.x - w.from.x) * g),
             constrain(y, mt, 1 - mt) - y + mt * (w.from.y + (w.to.y - w.from.y) * g) };
  }
  if (mvNeg[k] ? c > 3 * DEG : c < -3 * DEG) { // center dragged over to the other side: glide there
    mvNeg[k] = !mvNeg[k];
    mvGlide(k);
  }
  if (mvNeg[k]) c = -c;

  float dPan, tilt, panMax;
  if (fx.m.type != MV_WAVE && fx.m.type != MV_SWEEP) {
    bool circle = fx.m.type == MV_CIRCLE, eight = fx.m.type == MV_EIGHT;
    float Rp = size * min(45 * DEG, T / 2 - 5 * DEG);
    if (mvPolar[k] ? c > Rp + 10 * DEG : c < Rp + 5 * DEG) { mvPolar[k] = !mvPolar[k]; mvGlide(k); }
    if (mvPolar[k]) {
      // Center (almost) on the pan axis: draw around the axis itself. The motors then make long, even moves,
      // which look much smoother than the few coarse 8-bit steps of a small shape off the axis.
      if (circle) {                            // tilt stands still, pan goes once around, then back the same way
        const float K = 0.97f;                 // triangle wave with rounded corners
        panMax = min((float)M_PI, P / 2);
        dPan = panMax * asinf(K * sinf(a / 2)) / asinf(K);
        tilt = Rp;
      } else if (!eight) {                     // the outline once around, then back the same way
        const float K = 0.97f;
        float q = 0.5f + asinf(K * sinf(a / 2)) / asinf(K) / 2;
        Off o = shapeAt(fx.m.type, q, true);
        panMax = min((float)M_PI, P / 2);
        // The angle around the axis, without a jump where atan2 turns from 180 to -180 degrees
        float turn = 2 * (float)M_PI * q, th = q <= 0 || q >= 1 ? turn : turn + remainderf(atan2f(o.y, o.x) - turn, 2 * (float)M_PI);
        dPan = constrain(th - (float)M_PI, -panMax, panMax);
        tilt = atanf(tanf(Rp) * hypotf(o.x, o.y));
      } else {                                 // x = sin(a), y = 0.6 sin(2a) in polar form, tilt swings through the axis
        panMax = atanf(1.2f);
        dPan = atanf(1.2f * cosf(a));
        tilt = atanf(tanf(Rp) * sinf(a) * sqrtf(1 + 1.44f * cosf(a) * cosf(a)));
      }
    } else {
      float r = tanf(size * min(28 * DEG, T / 6));
      c = constrain(c, atanf(1.7f * r + 0.08f), T / 2 - atanf(r));
      // The shape is drawn on a surface: the ceiling (or floor) up to about 45 degrees, a wall facing the lamp beyond
      float nrm = c * constrain((c - 45 * DEG) / (15 * DEG), 0.0f, 1.0f);
      Off o = circle ? Off{ cosf(a), sinf(a) } : eight ? Off{ sinf(a), 0.6f * sinf(2 * a) } : shapeAt(fx.m.type, p, false);
      if (fx.m.type == MV_TRIANGLE) o = { o.y, o.x };          // one corner up
      float u = r * o.x, v = r * o.y;                          // along pan, along tilt
      float dx = sinf(c) + v * cosf(nrm), dy = u, dz = cosf(c) - v * sinf(nrm);
      tilt = atan2f(sqrtf(dx * dx + dy * dy), dz);
      dPan = atan2f(dy, dx);
      panMax = asinf(min(1.0f, r / sinf(c)));
    }
  } else {                                     // wave, sweep: swing around the pan axis
    float ay = fx.m.type == MV_WAVE ? size * min(20 * DEG, T / 8) : 0;
    c = constrain(c, min(30 * DEG, T / 4) + ay, T / 2 - ay);
    panMax = min(size * 90 * DEG, P / 2);
    dPan = panMax * sinf(a);
    tilt = c + ay * sinf(2 * (float)M_PI * sinf(a));   // follows pan, so the way back retraces the same wave
  }
  if (mvNeg[k]) tilt = -tilt;
  float m = min(panMax / P, 0.5f);             // near the end of the pan range the center moves inwards
  return { constrain(x, m, 1 - m) - x + side * dPan / P, 0.5f + tilt / T - y };
}

float axisGet(const uint8_t *o, int c, int fine) { return (o[c] * 256 + (fine >= 0 ? o[fine] : 0)) / (fine >= 0 ? 65535.0f : 65280.0f); }
void axisSet(uint8_t *o, int c, int fine, float v) {
  v = constrain(v, 0.0f, 1.0f);
  if (fine < 0) { o[c] = lroundf(v * 255); return; }
  uint16_t w = lroundf(v * 65535);
  o[c] = w >> 8; o[fine] = w & 255;
}

void hueRgb(float h, uint8_t *c) {   // h: 0..1, full saturation
  for (int i = 0; i < 3; i++) {
    float x = h * 6 + (i == 0 ? 0 : i == 1 ? 4 : 2);
    x = fabsf(fmodf(x, 6) - 3) - 1;
    c[i] = lroundf(constrain(x, 0.0f, 1.0f) * 255);
  }
}

void applyMove(uint8_t *o) {
  auto runs = [](size_t f) { return fx.m.type != MV_OFF && (fx.m.mask & ~hlMask) >> f & 1 && fixInfo[f].pan >= 0 && fixInfo[f].tilt >= 0; };
  int cnt = 0, n = 0;
  for (size_t f = 0; f < cfg.fx.size(); f++) cnt += runs(f);
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    const FixInfo &i = fixInfo[f];
    if (i.pan < 0 || i.tilt < 0) { mvNow[f] = { 0, 0 }; continue; }
    float x = axisGet(o, i.pan, i.panFine), y = axisGet(o, i.tilt, i.tiltFine);
    Off w = { 0, 0 };
    if (runs(f)) w = moveOffset(f, x, y, n++, cnt);
    uint32_t t = millis() - mvChanged[f];
    float k = t >= MV_BLEND ? 1 : (float)t / MV_BLEND;
    k = k * k * (3 - 2 * k);
    mvNow[f] = { mvFrom[f].x + (w.x - mvFrom[f].x) * k, mvFrom[f].y + (w.y - mvFrom[f].y) * k };
    if (mvNow[f].x == 0 && mvNow[f].y == 0) continue;
    axisSet(o, i.pan, i.panFine, x + mvNow[f].x);
    axisSet(o, i.tilt, i.tiltFine, y + mvNow[f].y);
  }
}

// Color of RGB fixture f, the n-th of cnt in the color effect
void fxColor(size_t f, int n, int cnt, uint8_t *rgb) {
  static const uint8_t STEPS[6][3] = { {255,0,0}, {255,180,0}, {0,255,0}, {0,255,255}, {0,0,255}, {160,0,255} };
  double cyc = beatPos / fx.c.beats;             // whole cycles (rainbow) or steps
  uint32_t step = (uint32_t)floor(cyc);
  Slot sl = slotOf(fx.c.order, n, cnt);
  float shift = (float)sl.i / sl.c * fx.c.phase / 360;
  if (fx.c.type == CO_RAINBOW) {
    float h = (float)(cyc - floor(cyc));
    h = (fx.c.rev ? -h : h) + shift;
    hueRgb(h - floorf(h), rgb);
  } else if (fx.c.type == CO_STEPS) {
    int i = step % 6;
    memcpy(rgb, STEPS[((fx.c.rev ? 6 - i : i) + lroundf(shift * 6)) % 6], 3);
  } else if (fx.c.type == CO_RANDOM) {           // always clearly different from the last one
    Hue &h = rndHue[fx.c.order == OR_ROW ? f : (size_t)sl.i];
    if (h.step != step) { h.step = step; h.hue += 0.2f + 0.6f * (esp_random() / 4294967296.0f); h.hue -= floorf(h.hue); }
    hueRgb(h.hue, rgb);
  } else {                                       // two colors: every other fixture has the other one, and they swap
    uint32_t c = (step + sl.i) % 2 ? fx.c2 : fx.c1;
    for (int i = 0; i < 3; i++) rgb[i] = c >> (16 - 8 * i);
  }
}

// Brightness (0..1) of the n-th of cnt fixtures in the brightness effect
float fxLevel(int n, int cnt) {
  double cyc = beatPos / fx.d.beats;
  Slot sl = slotOf(fx.d.order, n, cnt);
  if (fx.d.type == DI_CHASE) {                   // the light runs along the fixtures
    int i = (uint32_t)floor(cyc) % sl.c;
    return (fx.d.rev ? sl.c - 1 - i : i) == sl.i;
  }
  float shift = (float)sl.i / sl.c * (fx.d.type == DI_WAVE ? 1 : fx.d.phase / 360.0f);   // the wave always runs along
  float x = (float)(cyc - floor(cyc)) + (fx.d.rev ? shift : -shift);
  return 0.5f + 0.5f * cosf(x * 2 * (float)M_PI);   // the first fixture is brightest on the beat
}

void applyLight(uint8_t *o) {
  int cntC = 0, cntD = 0, nC = 0, nD = 0;
  auto inC = [](size_t f) { return fx.c.type && (fx.c.mask >> f & 1) && fixInfo[f].hasRgb; };
  auto inD = [](size_t f) { return fx.d.type && (fx.d.mask >> f & 1) && fixInfo[f].hasLight; };
  for (size_t f = 0; f < cfg.fx.size(); f++) { cntC += inC(f); cntD += inD(f); }
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    size_t a = cfg.fx[f].off, e = a + cfg.fx[f].ch.size();
    if (inC(f)) {
      uint8_t rgb[3];
      fxColor(f, nC++, cntC, rgb);
      for (size_t c = a; c < e; c++) {
        if (chKind[c] >= K_RED && chKind[c] <= K_BLUE) o[c] = rgb[chKind[c] - K_RED];
        else if (chKind[c] == K_COLOR) o[c] = 0;
      }
    }
    if (!inD(f)) continue;
    float level = fxLevel(nD++, cntD);
    for (size_t c = a; c < e; c++)                              // effects leave the laser alone
      if (chKind[c] != K_LASER && (fixInfo[f].hasDimmer ? chKind[c] == K_DIMMER : chLight[c])) o[c] = lroundf(o[c] * level);
  }
}

// ---------------------------------------------------------------- Faders (call with mtx held)
// Looks up the scenes of the faders again, after scenes, palettes, fixtures or faders were saved
void refreshSubs() {
  for (auto &u : subs) {
    int si = u.scene ? findScene(u.ref) : -1;
    if (si < 0) { u.v.clear(); continue; }
    u.v.assign(MAXV, 0);
    sceneValues(si, u.v.data());
  }
}

// Scene faders: highest takes precedence. The brightness of every color is compared as it comes out of the lamp (dimmer x
// color), so two scenes can be faded into each other. Everything that has no brightness (gobo, strobe...) comes from the
// brightest one. The heads do not move.
void applySubs(uint8_t *o) {
  bool any = false;
  for (auto &u : subs) any |= u.scene && u.level && u.v.size();
  if (!any) return;
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    size_t a = cfg.fx[f].off, e = a + cfg.fx[f].ch.size(), n = e - a, mainDim = MAXV;
    for (size_t c = a; c < e && mainDim == MAXV; c++) if (chKind[c] == K_DIMMER) mainDim = c;
    auto isColor = [](size_t c) { return chKind[c] >= K_RED && chKind[c] <= K_COLOR; };
    // the brightness of a set of values: its dimmer, or its brightest color
    auto light = [&](const uint8_t *v) {
      if (mainDim < MAXV) return (int)v[mainDim];
      int m = 0;
      for (size_t c = a; c < e; c++) if (isColor(c)) m = max<int>(m, v[c]);
      return m;
    };
    float out[MAXCH], best = light(o), top = best;             // out: dimmer x color, 0..255
    const uint8_t *win = nullptr;
    for (size_t i = 0; i < n; i++) out[i] = isColor(a + i) && mainDim < MAXV ? o[a + i] * best / 255 : o[a + i];
    for (auto &u : subs) {
      if (!u.scene || !u.level || u.v.empty()) continue;
      const uint8_t *v = u.v.data();
      float k = u.level / 255.0f, l = light(v) * k;
      for (size_t i = 0; i < n; i++) {
        size_t c = a + i;
        if (chKind[c] == K_LASER) o[c] = max<int>(o[c], lroundf(v[c] * k));
        else if (isColor(c)) out[i] = max(out[i], mainDim < MAXV ? v[c] * l / 255 : v[c] * k);
      }
      if (l > best) { best = l; win = v; }
      top = max(top, l);
    }
    if (top <= 0) continue;
    for (size_t i = 0; i < n; i++) {
      size_t c = a + i;
      if (isColor(c)) o[c] = mainDim < MAXV ? min(255L, lroundf(out[i] * 255 / top)) : lroundf(out[i]);
      else if (c == mainDim) o[c] = lroundf(top);
      else if (win && !chHead[c] && chKind[c] != K_LASER) o[c] = win[c];
    }
  }
}

// The master dimmer and the group faders
void applyMaster(uint8_t *o) {
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    float m = masterDim / 100.0f;
    for (auto &u : subs) if (!u.scene && (!u.mask || (u.mask >> f & 1))) m *= u.level / 255.0f;
    if (m == 1) continue;
    for (size_t c = cfg.fx[f].off, e = c + cfg.fx[f].ch.size(); c < e; c++)
      if (chKind[c] == K_LASER || (fixInfo[f].hasDimmer ? chKind[c] == K_DIMMER : chLight[c])) o[c] = lroundf(o[c] * m);
  }
}

// ---------------------------------------------------------------- Highlight and Locate (call with mtx held)
void setHighlight(Mask m, bool home) {
  if (m != hlMask) mvGlideAll();            // the movement effect stops for these fixtures, and starts again afterwards
  hlMask = m;
  hlHome = m && home;
  stateDirty = true;
}

// Only changes the output, so everything is as before when it is switched off. The master dimmer does not dim it.
void applyHighlight(uint8_t *o) {
  if (!hlMask) return;
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    bool on = hlMask >> f & 1;
    const FixInfo &i = fixInfo[f];
    for (size_t c = cfg.fx[f].off, e = c + cfg.fx[f].ch.size(); c < e; c++) {
      if (!on) { if (chLight[c]) o[c] = 0; }
      else if (chPart[c] != PP_POS) o[c] = chHi[c];
    }
    if (!on || !hlHome) continue;
    if (i.pan >= 0) axisSet(o, i.pan, i.panFine, 0.5f);
    if (i.tilt >= 0) axisSet(o, i.tilt, i.tiltFine, 0.5f);
  }
}

// The last step for the head: keeps it within the fixture's limits, then turns the direction around for one that is
// mounted the other way. Everything before this works with positions as they are on the pad.
void applyMounting(uint8_t *o) {
  auto axis = [o](int c, int fine, uint8_t lo, uint8_t hi, bool inv) {
    if (c < 0 || (lo == 0 && hi == 255 && !inv)) return;
    float v = constrain(axisGet(o, c, fine), lo / 255.0f, hi / 255.0f);
    axisSet(o, c, fine, inv ? 1 - v : v);
  };
  for (size_t f = 0; f < cfg.fx.size(); f++) {
    const Fixture &x = cfg.fx[f];
    const FixInfo &i = fixInfo[f];
    axis(i.pan, i.panFine, x.panMin, x.panMax, x.panInv);
    axis(i.tilt, i.tiltFine, x.tiltMin, x.tiltMax, x.tiltInv);
  }
}

// ---------------------------------------------------------------- DMX output (separate FreeRTOS task)
void buildFrame() {
  uint8_t frame[513];
  frame[0] = 0;
  if (artActive()) {
    lock(); memcpy(frame + 1, artBuf, 512); unlock();
  } else {
    static uint8_t out[MAXV];
    memset(frame + 1, 0, 512);
    lock();
    memcpy(out, val, sizeof(out));
    applyFlash(out);
    applyMove(out);
    applyLight(out);
    applySubs(out);
    applyMaster(out);
    applyHighlight(out);
    applyMounting(out);
    // Blackout: only light-emitting channels go to 0, the head does not move
    for (auto &f : cfg.fx)
      for (size_t i = 0; i < f.ch.size(); i++) {
        int a = f.start + i;            // 1-based DMX address
        if (a >= 1 && a <= 512) frame[a] = (blackout && chLight[f.off + i]) || (laserLock && chKind[f.off + i] == K_LASER) ? 0 : out[f.off + i];
      }
    unlock();
  }
  memcpy(dmxOut, frame, sizeof(frame));
}

void dmxTask(void *) {
  // DMX512: 250 kbaud, 8N2. The BREAK is generated by sending one 0x00 byte at a
  // lower baud rate (83333): 9 bits x 12us = 108us low (BREAK); its stop bits
  // then form the "mark after break".
  Serial2.begin(250000, SERIAL_8N2, DMX_RX_PIN, DMX_TX_PIN);
  for (;;) {
    if (otaRunning) { vTaskDelay(pdMS_TO_TICKS(50)); continue; }   // fixtures hold their last values
    buildFrame();
    Serial2.flush();
    Serial2.updateBaudRate(83333);
    Serial2.write((uint8_t)0);
    Serial2.flush();
    Serial2.updateBaudRate(250000);
    Serial2.write(dmxOut, sizeof(dmxOut));
    Serial2.flush();
    dmxFrames = dmxFrames + 1;
    vTaskDelay(pdMS_TO_TICKS(4));        // roughly 35 refreshes per second
  }
}

// ---------------------------------------------------------------- Network input: Art-Net and sACN (E1.31)
// Takes over the DMX values of a packet, if no other kind of input is active
void netData(NetIn from, const uint8_t *p, int n) {
  if (artLast && netIn != from) return;
  n = constrain(n, 0, 512);
  lock();
  memcpy(artBuf, p, n);
  memset(artBuf + n, 0, 512 - n);
  unlock();
  if (!artLast) stateDirty = true;
  netIn = from;
  artLast = max<uint32_t>(millis(), 1);
}

void artnetPacket(const uint8_t *p, int len) {
  if (len < 18 || memcmp(p, "Art-Net", 8) || p[8] != 0x00 || p[9] != 0x50 || (p[14] | p[15] << 8) != cfg.artnetUni) return;
  netData(IN_ARTNET, p + 18, min(p[16] << 8 | p[17], len - 18));
}

// sACN: several desks can send the same universe. The one with the highest priority is heard, among equals the first one,
// until it says goodbye or is silent for 2.5 s.
struct { uint8_t cid[16]; uint8_t prio, seq; uint32_t last; } sacnSrc = {};
void sacnPacket(const uint8_t *p, int len) {
  auto u16 = [p](int i) { return p[i] << 8 | p[i + 1]; };
  auto vec = [p](int i, uint32_t v) { return ((uint32_t)p[i] << 24 | p[i + 1] << 16 | p[i + 2] << 8 | p[i + 3]) == v; };
  if (len < 126 || u16(0) != 0x10 || memcmp(p + 4, "ASC-E1.17\0\0", 12) || !vec(18, 4) || !vec(40, 2) || p[117] != 2 || p[118] != 0xA1) return;
  if (u16(113) != cfg.sacnUni || (p[112] & 0x80)) return;              // another universe, or only a preview
  uint32_t now = max<uint32_t>(millis(), 1);
  bool alive = sacnSrc.last && now - sacnSrc.last < 2500, same = alive && !memcmp(sacnSrc.cid, p + 22, 16);
  if (alive && !same && p[108] <= sacnSrc.prio) return;
  if (p[112] & 0x40) {                                                 // the desk stops sending
    if (same) { sacnSrc.last = 0; if (netIn == IN_SACN && artLast) { artLast = 0; stateDirty = true; } }
    return;
  }
  int8_t step = p[111] - sacnSrc.seq;
  if (same && step <= 0 && step > -20) return;                         // arrived late
  memcpy(sacnSrc.cid, p + 22, 16);
  sacnSrc.prio = p[108]; sacnSrc.seq = p[111]; sacnSrc.last = now;
  int n = u16(123) - 1;                                                // the first value is the DMX start code
  if (p[125] == 0 && n > 0) netData(IN_SACN, p + 126, min(n, len - 126));
}

// Joins the multicast group of a universe (239.255.x.y) on both networks, BeamPad's own and the home WiFi; 0 = only leaves
// the last one. Without this only data sent straight to BeamPad's address would arrive.
void sacnJoin(uint16_t uni) {
  static ip4_addr_t group;
  static bool joined = false;
  ip4_addr_t next;
  IP4_ADDR(&next, 239, 255, uni >> 8, uni & 255);
  ip4_addr_t *now = uni ? &next : nullptr;
  esp_netif_tcpip_exec([](void *a) -> esp_err_t {
    ip4_addr_t *n = (ip4_addr_t *)a;
    if (joined) igmp_leavegroup(IP4_ADDR_ANY4, &group);
    joined = n;
    if (n) { group = *n; igmp_joingroup(IP4_ADDR_ANY4, &group); }
    return ESP_OK;
  }, now);
}

void netPoll() {
  static bool artOpen = false;
  static uint16_t uni = 0;                // the sACN universe that is open, 0 = none
  static bool sta = false;
  if (artOpen != cfg.artnet) {            // switched in the settings; the sockets are only touched from here
    artOpen = cfg.artnet;
    if (artOpen) udp.begin(6454); else udp.stop();
    if (netIn == IN_ARTNET) artLast = 0;
    stateDirty = true;
  }
  uint16_t want = cfg.sacn ? cfg.sacnUni : 0;
  bool up = WiFi.status() == WL_CONNECTED;
  if (uni != want || (want && up && !sta)) {   // also when the home WiFi has just come up
    if (!uni && want) sacnUdp.begin(5568);
    if (uni && !want) sacnUdp.stop();
    if (uni != want) { if (netIn == IN_SACN) artLast = 0; sacnSrc.last = 0; stateDirty = true; }
    uni = want;
    sacnJoin(uni);
  }
  sta = up;
  if (artLast && millis() - artLast > (netIn == IN_SACN ? 2500 : 3000)) { artLast = 0; stateDirty = true; }   // no more data: back to our own light
  static uint8_t p[638];
  auto drain = [](WiFiUDP &u, void (*packet)(const uint8_t *, int)) {
    while (u.parsePacket() > 0) {
      int len = u.read(p, sizeof(p));
      u.clear();                          // drop the rest of an oversized packet, or no other one would ever be received
      packet(p, len);
    }
  };
  if (artOpen) drain(udp, artnetPacket);
  if (uni) drain(sacnUdp, sacnPacket);
}

// ---------------------------------------------------------------- State broadcast to the phone(s)
// Palettes in use, same form as in a scene: [[position, color, gobo, ...], ...] without the empty ones at the end
void writeRefs(JsonArray pr) {
  for (size_t k = 0; k < cfg.fx.size(); k++) {
    JsonArray q = pr.add<JsonArray>();
    int n = PARTS;
    while (n > 2 && !palRef[n - 1][k].length()) n--;
    for (int j = 0; j < n; j++) q.add(palRef[j][k]);
  }
}

String stateJson() {
  JsonDocument d;
  d["t"] = "state";
  JsonArray v = d["v"].to<JsonArray>();
  lock();
  for (size_t i = 0; i < cfg.total; i++) v.add(val[i]);
  if (playIdx >= 0) { d["play"] = shows[playIdx].id; d["step"] = stepIdx; d["go"] = allGo; }
  else d["play"] = nullptr;
  d["bo"] = blackout;
  writeFx(d["fx"].to<JsonObject>(), fxBase);
  JsonArray lit = d["lit"].to<JsonArray>();
  for (size_t i = 0; i < pads.size(); i++) if (padLit(i)) lit.add(pads[i].id);
  writeRefs(d["pr"].to<JsonArray>());
  JsonArray sm = d["sm"].to<JsonArray>();   // where the faders are, 0..255
  for (auto &u : subs) sm.add(u.level);
  if (hlMask) { d["hl"]["f"] = hlMask; d["hl"]["h"] = hlHome; }
  d["md"] = masterDim;
  d["ms"] = masterSpeed;
  d["bpm"] = lroundf(bpm * 10) / 10.0;
  unlock();
  d["art"] = artActive();
  if (artActive()) d["src"] = netIn == IN_SACN ? "sACN" : "Art-Net";
  d["rev"] = dataRev;
  String s;
  serializeJson(d, s);
  return s;
}

// ---------------------------------------------------------------- Last state, to go on with after a power cut
String lastJson() {                       // call with mtx held
  JsonDocument d;
  bool timed = playIdx >= 0 && !allGo && !hasGo(shows[playIdx]);   // changes by itself all the time: only keep which show it is, to spare the flash
  if (playIdx >= 0) { d["play"] = shows[playIdx].id; if (!timed) { d["step"] = stepIdx; d["go"] = allGo; } }
  else {
    JsonArray v = d["v"].to<JsonArray>();
    for (size_t i = 0; i < cfg.total; i++) v.add(fading ? fadeTo[i] : val[i]);
    d["cs"] = curScene;
    writeRefs(d["pr"].to<JsonArray>());
  }
  if (!timed) writeFx(d["fx"].to<JsonObject>(), fxBase);
  d["md"] = masterDim;
  d["ms"] = masterSpeed;
  d["bo"] = blackout;
  JsonArray sm = d["sm"].to<JsonArray>();
  for (auto &u : subs) sm.add(u.level);
  String s;
  serializeJson(d, s);
  return s;
}

void restoreLast() {
  JsonDocument d;
  if (deserializeJson(d, readFile("/last.json", "")) || !d.is<JsonObject>()) return;
  laserLock = true;
  masterDim = constrain((int)(d["md"] | 100), 0, 100);
  masterSpeed = constrain((int)(d["ms"] | 100), 10, 200);
  blackout = d["bo"] | false;
  JsonArrayConst v = d["v"], sm = d["sm"];
  if (sm.size() == subs.size()) for (size_t i = 0; i < subs.size(); i++) subs[i].level = constrain((int)(sm[i] | 0), 0, 255);
  if (d["play"].is<const char *>()) {
    playShow(findShow(d["play"] | ""), d["step"] | 0, d["go"] | false);
    if (playIdx < 0) return;                // the show is gone
    if (fading) startFade(fadeTo, 0);
  } else if (v.size() == cfg.total) {       // else the fixtures were changed: the values would go to the wrong channels
    static uint8_t t[MAXV];
    for (size_t i = 0; i < cfg.total; i++) t[i] = chKind[i] == K_LASER ? 0 : constrain((int)(v[i] | 0), 0, 255);
    startFade(t, 0);
    curScene = d["cs"] | "";
    std::vector<PalRef> pr;
    readRefs(d["pr"], pr);
    clearRefs();
    for (auto &x : pr) palRef[x.part][x.fix] = x.id;
  } else return;
  if (d["fx"].is<JsonObject>()) { Fx n; readFx(d["fx"], n); setFx(n); }
}

// Called from loop(). Saves 3 s after the last change, and only if something is different, to spare the flash.
void keepLast(uint32_t now) {
  static uint32_t look = 0, since = 0;
  static bool pending = false;
  static String seen, saved;
  if (now - look < 500) return;
  look = now;
  if (lastDirty) {
    lastDirty = false;
    String s;
    lock();
    bool on = cfg.autoplay == LAST_STATE;
    if (on) s = lastJson();
    unlock();
    if (!on) { pending = false; seen = ""; return; }
    if (s != seen) { seen = s; since = now; pending = true; }
  }
  if (!pending || now - since < 3000) return;
  pending = false;
  if (seen != saved && writeFile("/last.json", seen)) saved = seen;
}

uint32_t fadeOf(JsonVariantConst v) { return constrain((long)(v | 0L), 0L, 3600000L); }

void handleWsMessage(AsyncWebSocketClient *client, const char *data, size_t len) {
  JsonDocument d;
  if (deserializeJson(d, data, len)) return;
  String c = d["c"] | "";
  lock();
  if (c != "state" && c != "hl") laserLock = false;
  if (hlMask && (c == "all" || c == "scene" || c == "play" || c == "go" || c == "back" || c == "pad" || c == "stop" || c == "defaults")) setHighlight(0, false);
  if (c == "set") {                         // {"c":"set","v":{"5":255,"7":10}}
    stopShow();                             // a running fade goes on for all the other channels
    curScene = "";
    for (JsonPair kv : d["v"].as<JsonObject>()) {
      int i = atoi(kv.key().c_str());
      if (i < 0 || i >= (int)cfg.total) continue;
      uint8_t x = constrain(kv.value().as<int>(), 0, 255);
      if (chPart[i] == PP_POS) hlHome = false;                      // Locate: from here on it is aimed by hand
      if (x != (fading ? fadeTo[i] : val[i]) && chPart[i] != PP_NONE)   // no longer what the palette says
        for (size_t k = 0; k < cfg.fx.size(); k++)
          if (i >= cfg.fx[k].off && i < (int)(cfg.fx[k].off + cfg.fx[k].ch.size())) palRef[chPart[i]][k] = "";
      val[i] = fadeTo[i] = x;
      fadeFrom[i] = x;
    }
    stateDirty = true;
  } else if (c == "all") {                  // {"c":"all","v":[...],"fade":0}
    stopShow();
    static uint8_t t[MAXV];
    memcpy(t, val, MAXV);
    int i = 0;
    for (JsonVariant x : d["v"].as<JsonArray>()) { if (i >= (int)cfg.total) break; t[i++] = constrain(x.as<int>(), 0, 255); }
    startFade(t, fadeOf(d["fade"]));
    curScene = "";
    clearRefs();
  } else if (c == "scene") {                // {"c":"scene","id":"...","fade":1000}
    int si = findScene(d["id"] | "");
    if (si >= 0) { stopShow(); startScene(si, fadeOf(d["fade"])); curScene = scenes[si].id; }
  } else if (c == "play") {                 // {"c":"play","id":"...","go":true} – go: every step waits for the GO button
    playShow(findShow(d["id"] | ""), 0, d["go"] | false);
  } else if (c == "go" || c == "back") {    // steps the running show
    cueStep(c == "back");
  } else if (c == "pal") {                  // {"c":"pal","id":"...","f":fixture mask (0 = all),"fade":0}
    int pi = findPal(d["id"] | "");
    if (pi >= 0) {
      if (pals[pi].part == PP_POS) hlHome = false;
      startPalette(pi, d["f"] | (Mask)0, fadeOf(d["fade"]));
    }
  } else if (c == "hl") {                   // {"c":"hl","f":fixture mask,"h":true} – highlight, h: point to the middle as well; f 0 = off
    setHighlight(d["f"] | (Mask)0, d["h"] | false);
  } else if (c == "sub") {                  // {"c":"sub","v":{"fader id":0..255}}
    for (JsonPair kv : d["v"].as<JsonObject>())
      for (auto &u : subs) if (u.id == kv.key().c_str()) u.level = constrain(kv.value().as<int>(), 0, 255);
    stateDirty = true;
  } else if (c == "pad") {                  // {"c":"pad","id":"..."} = tap; held pads: "down":true (repeated while held), then false
    String id = d["id"] | "";
    int i = findPad(id);
    if (i >= 0 && pads[i].hold) holdPad(client->id(), id, d["down"] | false);
    else if (i >= 0) tapPad(i);
  } else if (c == "stop") {                 // stops the show and the effects, the light stays as it is
    stopShow(); stopFx();
  } else if (c == "fx") {                   // {"c":"fx","fx":{"m":{"t":1,"f":1}}} – see readFx()
    Fx n = fxBase;
    readFx(d["fx"], n);
    setFx(n);
  } else if (c == "master") {               // {"c":"master","dim":80,"speed":150}
    masterDim = constrain((int)(d["dim"] | (int)masterDim), 0, 100);
    masterSpeed = constrain((int)(d["speed"] | (int)masterSpeed), 10, 200);
    stateDirty = true;
  } else if (c == "bpm") {                  // {"c":"bpm","v":128,"tap":true} – tap: this moment is a beat
    float v = d["v"] | 0.0f;
    if (v > 0 && v != bpm) { bpm = constrain(v, 40.0f, 240.0f); bpmSaveAt = millis() + 3000; if (!bpmSaveAt) bpmSaveAt = 1; }
    if (d["tap"] | false) beatPos = floor(beatPos + 0.5);
    stateDirty = true;
  } else if (c == "blackout") {
    blackout = d["on"] | false; stateDirty = true;
  } else if (c == "defaults") {
    stopShow(); stopFx(); applyDefaults(); curScene = ""; clearRefs();
    for (auto &u : subs) u.level = u.scene ? 0 : 255;
  } else if (c == "state") {                // asks for the current state; the phone also uses it to check the connection
    stateDirty = true;
  }
  unlock();
}

#define MAX_WS 8192            // bytes, longest message accepted from a phone

void onWsEvent(AsyncWebSocket *srv, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    client->text(stateJson());
  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    if (!info->final || info->opcode != WS_TEXT || info->len > MAX_WS) return;
    if (info->index == 0 && info->len == len) return handleWsMessage(client, (const char *)data, len);
    // The message arrived in several TCP packets: collect it first
    if (info->index == 0) { free(client->_tempObject); client->_tempObject = malloc(info->len); }
    char *buf = (char *)client->_tempObject;
    if (!buf) return;
    memcpy(buf + info->index, data, len);
    if (info->index + len < info->len) return;
    handleWsMessage(client, buf, info->len);
    free(buf);
    client->_tempObject = nullptr;
  } else if (type == WS_EVT_DISCONNECT) {
    free(client->_tempObject);
    client->_tempObject = nullptr;
  }
}

// ---------------------------------------------------------------- HTTP
size_t maxBody = 60000;        // bytes, longest JSON accepted; more if the board has PSRAM

// Collect the POST body into a malloc'd buffer (the library frees it with free()).
void collectBody(AsyncWebServerRequest *r, uint8_t *data, size_t len, size_t index, size_t total) {
  if (total > maxBody) return;
  if (index == 0) { r->_tempObject = malloc(total + 1); if (r->_tempObject) ((char *)r->_tempObject)[total] = 0; }
  if (r->_tempObject) memcpy((char *)r->_tempObject + index, data, len);
}

void sendOk(AsyncWebServerRequest *r) { r->send(200, "application/json", "{\"ok\":true}"); }
void sendErr(AsyncWebServerRequest *r, const char *m, int code = 400) { r->send(code, "application/json", String("{\"ok\":false,\"err\":\"") + m + "\"}"); }

// The custom header keeps other web sites from sending anything here through the phone's browser
bool ours(AsyncWebServerRequest *r) {
  if (r->hasHeader("X-BeamPad")) return true;
  sendErr(r, "X-BeamPad header missing", 403);
  return false;
}

// Takes over the uploaded JSON. X-Rev = the dataRev the phone's copy is from: each save replaces a whole list, so a phone
// with an old copy would wipe out what another one has saved since.
bool takeBody(AsyncWebServerRequest *r, String &b) {
  if (!ours(r)) return false;
  if (r->contentLength() > maxBody) { sendErr(r, "too big", 413); return false; }
  if (r->hasHeader("X-Rev") && r->header("X-Rev") != String(dataRev)) { sendErr(r, "changed", 409); return false; }
  if (!r->_tempObject) { sendErr(r, "no data"); return false; }
  b = (const char *)r->_tempObject;
  free(r->_tempObject);                   // a large list is in memory several times while it is saved
  r->_tempObject = nullptr;
  return true;
}

void sendSaved(AsyncWebServerRequest *r, bool restart = false) {
  r->send(200, "application/json", String("{\"ok\":true,\"rev\":") + String(dataRev) + (restart ? ",\"restart\":true}" : "}"));
}

uint32_t langSum = 0;          // checksum of /lang.json (the language file loaded in the web UI), 0 = there is none

void loadLangSum() {
  String s = readFile("/lang.json", "");
  langSum = s.length() ? checksum(s) : 0;
}

bool isLangFile(const String &s) {        // valid JSON with a language code; the texts are checked by the web UI
  JsonDocument d, filter;
  filter["_code"] = true;
  return !deserializeJson(d, s, DeserializationOption::Filter(filter)) && d["_code"].is<const char *>();
}

String dataJson() {
  String s;
  s.reserve(rawConfig.length() + rawScenes.length() + rawShows.length() + rawPads.length() + rawPals.length() + rawGroups.length() + rawSubs.length() + 400);
  s += "{\"fw\":\"" FW_VERSION "\",\"rev\":";
  s += String(dataRev); s += ",\"config\":";
  s += rawConfig; s += ",\"scenes\":"; s += rawScenes; s += ",\"shows\":"; s += rawShows; s += ",\"pads\":"; s += rawPads; s += ",\"pals\":"; s += rawPals; s += ",\"groups\":"; s += rawGroups; s += ",\"subs\":"; s += rawSubs;
  s += ",\"maxBody\":"; s += (uint32_t)maxBody;
  s += ",\"lang\":"; s += String(langSum);
  s += ",\"ip\":\""; s += WiFi.localIP().toString(); s += "\",\"sta\":"; s += (WiFi.status() == WL_CONNECTED ? "true" : "false");
  const esp_partition_t *p = esp_ota_get_next_update_partition(nullptr);
  s += ",\"chip\":\"" CONFIG_IDF_TARGET "\",\"otaMax\":"; s += p ? (uint32_t)p->size : 0;
  s += "}";
  return s;
}

// ---------------------------------------------------------------- Status of the ESP32
// Called from loop() every 2 s
void measure() {
  static uint32_t last = 0, frames = 0;
  uint32_t now = millis(), n = dmxFrames;
  if (now != last) dmxRate = (n - frames) * 1000.0f / (now - last);
  last = now; frames = n;
  float c = temperatureRead();
  chipTemp = c;
  if (!isnan(c) && (isnan(chipTempMax) || c > chipTempMax)) chipTempMax = c;
}

const char *resetReason() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "power";
    case ESP_RST_SW: return "software";
    case ESP_RST_PANIC: return "crash";
    case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: return "watchdog";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_EXT: return "button";
    default: return "other";
  }
}

String statusJson() {
  JsonDocument d;
  float c = chipTemp, m = chipTempMax;
  if (!isnan(c)) { d["temp"] = lroundf(c); d["tempMax"] = lroundf(m); }
  d["up"] = (uint32_t)(esp_timer_get_time() / 1000000);   // seconds; millis() would start again after 49 days
  d["reset"] = resetReason();
  d["model"] = ESP.getChipModel();
  d["mhz"] = getCpuFrequencyMhz();
  d["heap"] = ESP.getFreeHeap();
  d["heapMin"] = ESP.getMinFreeHeap();    // the least there has been since the start
  d["heapSize"] = ESP.getHeapSize();
  d["fs"] = LittleFS.usedBytes();
  d["fsSize"] = LittleFS.totalBytes();
  d["dmx"] = lroundf(dmxRate);
  d["art"] = artActive();
  if (artActive()) d["src"] = netIn == IN_SACN ? "sACN" : "Art-Net";
  d["ws"] = ws.count();
  JsonObject ap = d["ap"].to<JsonObject>();
  ap["ip"] = WiFi.softAPIP().toString();
  ap["ch"] = WiFi.channel();              // one radio: the home WiFi is on the same channel
  JsonArray ph = ap["rssi"].to<JsonArray>();   // signal of each device on the BeamPad WiFi, in dBm
  wifi_sta_list_t l;
  if (esp_wifi_ap_get_sta_list(&l) == ESP_OK) for (int i = 0; i < l.num; i++) ph.add(l.sta[i].rssi);
  if (WiFi.status() == WL_CONNECTED) {
    JsonObject st = d["sta"].to<JsonObject>();
    st["ssid"] = WiFi.SSID();
    st["ip"] = WiFi.localIP().toString();
    st["rssi"] = WiFi.RSSI();
  }
  String s;
  serializeJson(d, s);
  return s;
}

// ---------------------------------------------------------------- Firmware update over WiFi (OTA)
// Until markFirmwareGood() runs, the bootloader goes back to the previous version on the next reset,
// so a new version that crashes or hangs early undoes itself.
extern "C" bool verifyRollbackLater() { return true; }
void markFirmwareGood() { esp_ota_mark_app_valid_cancel_rollback(); }

AsyncWebServerRequest *otaReq = nullptr;   // the request that is uploading (only one at a time)
String otaErr;

void otaBody(AsyncWebServerRequest *r, uint8_t *data, size_t len, size_t index, size_t total) {
  if (index == 0) {
    if (otaRunning || needRestart || !r->hasHeader("X-BeamPad")) return;
    otaReq = r;
    otaErr = "";
    otaRunning = true;
    r->onDisconnect([r]() {
      if (otaReq != r) return;
      if (Update.isRunning()) Update.abort();   // connection lost: the running version stays
      otaReq = nullptr;
      otaRunning = false;
    });
    if (!Update.begin(total, U_FLASH)) otaErr = Update.errorString();
  }
  if (otaReq != r || otaErr.length()) return;
  if (Update.write(data, len) != len) { otaErr = Update.errorString(); Update.abort(); }
}

void otaDone(AsyncWebServerRequest *r) {
  if (otaReq != r) return sendErr(r, "update refused");
  if (!otaErr.length() && !Update.end()) otaErr = Update.errorString();   // also verifies checksum and chip
  if (!otaErr.length()) { restartIn(1000); return sendOk(r); }
  if (Update.isRunning()) Update.abort();
  otaReq = nullptr;
  otaRunning = false;
  sendErr(r, otaErr.c_str());
}

// Upload from the Arduino IDE: BeamPad shows up under Tools > Port as a network port.
// The IDE asks for a password: it is the password of the BeamPad WiFi (any text if that is empty).
bool ideOta = false;
void setupIdeOta() {
  ArduinoOTA.setMdnsEnabled(false);   // setupWifi() already started mDNS
  if (cfg.apPass.length()) ArduinoOTA.setPassword(cfg.apPass.c_str());
  ArduinoOTA.onPrepare([]() { ideOta = true; otaRunning = true; });
  ArduinoOTA.begin();
  MDNS.enableArduino(3232, cfg.apPass.length() > 0);
}
void ideOtaPoll() {
  if (otaReq) return;                 // a web upload is in progress
  ArduinoOTA.handle();                // returns after the upload only if it failed, otherwise the ESP32 restarts
  if (ideOta) { ideOta = false; otaRunning = false; }
}

void setupHttp() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *r) {
    AsyncWebServerResponse *res = r->beginResponse(200, "text/html; charset=utf-8", (const uint8_t *)INDEX_HTML, strlen(INDEX_HTML));
    res->addHeader("Cache-Control", "no-cache");
    r->send(res);
  });

  server.on("/icon.png", HTTP_GET, [](AsyncWebServerRequest *r) {
    AsyncWebServerResponse *res = r->beginResponse(200, "image/png", ICON_PNG, ICON_PNG_LEN);
    res->addHeader("Cache-Control", "max-age=86400");
    r->send(res);
  });

  server.on("/api/data", HTTP_GET, [](AsyncWebServerRequest *r) {
    lock(); String s = dataJson(); unlock();
    r->send(200, "application/json", s);
  });

  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *r) { r->send(200, "application/json", statusJson()); });

  server.on("/api/config", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    Config c;
    if (!parseConfig(b, c)) return sendErr(r, "invalid config");
    bool wifiChanged = c.apSsid != cfg.apSsid || c.apPass != cfg.apPass || c.staSsid != cfg.staSsid ||
                       c.staPass != cfg.staPass || c.host != cfg.host;
    if (!writeFile("/config.json", b)) return sendErr(r, "save failed");
    lock();
    stopShow();
    keepValues(c);
    cfg = c; rawConfig = std::move(b);
    dataRev++;
    rebuildChannelTables();
    curScene = "";
    clearRefs();
    releasePads();
    setHighlight(0, false);
    refreshSubs();
    unlock();
    if (wifiChanged) restartIn(1500);
    sendSaved(r, wifiChanged);
  }, nullptr, collectBody);

  server.on("/api/scenes", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    std::vector<Scene> v;
    if (!parseScenes(b, v)) return sendErr(r, "invalid scenes");
    if (!writeFile("/scenes.json", b)) return sendErr(r, "save failed");
    lock(); stopShow(); releasePads(); scenes.swap(v); rawScenes = std::move(b); refreshSubs(); dataRev++; stateDirty = true; unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  server.on("/api/shows", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    std::vector<Show> v;
    if (!parseShows(b, v)) return sendErr(r, "invalid shows");
    if (!writeFile("/shows.json", b)) return sendErr(r, "save failed");
    lock(); stopShow(); shows.swap(v); rawShows = std::move(b); dataRev++; stateDirty = true; unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  server.on("/api/pads", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    std::vector<Pad> v;
    if (!parsePads(b, v)) return sendErr(r, "invalid pads");
    if (!writeFile("/pads.json", b)) return sendErr(r, "save failed");
    lock(); releasePads(); pads.swap(v); rawPads = std::move(b); dataRev++; stateDirty = true; unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  server.on("/api/palettes", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    std::vector<Palette> v;
    if (!parsePals(b, v)) return sendErr(r, "invalid palettes");
    if (!writeFile("/pals.json", b)) return sendErr(r, "save failed");
    lock();
    releasePads(); pals.swap(v); rawPals = std::move(b); dataRev++;
    for (auto &q : palRef) for (auto &x : q) if (findPal(x) < 0) x = "";
    refreshSubs();
    stateDirty = true;
    unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  server.on("/api/subs", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    std::vector<Sub> v;
    if (!parseSubs(b, v)) return sendErr(r, "invalid faders");
    if (!writeFile("/subs.json", b)) return sendErr(r, "save failed");
    lock();
    for (auto &n : v) for (auto &u : subs) if (u.id == n.id && u.scene == n.scene) n.level = u.level;   // the faders stay where they are
    subs.swap(v); rawSubs = std::move(b); refreshSubs(); dataRev++; stateDirty = true;
    unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  server.on("/api/groups", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    if (!isJsonArray(b)) return sendErr(r, "invalid groups");
    if (!writeFile("/groups.json", b)) return sendErr(r, "save failed");
    lock(); rawGroups = std::move(b); dataRev++; stateDirty = true; unlock();
    sendSaved(r);
  }, nullptr, collectBody);

  // The language file: only the web UI uses it. An empty object removes it.
  server.on("/api/lang", HTTP_GET, [](AsyncWebServerRequest *r) { r->send(200, "application/json", readFile("/lang.json", "{}")); });

  server.on("/api/lang", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b;
    if (!takeBody(r, b)) return;
    bool none = b == "{}";
    if (!none && !isLangFile(b)) return sendErr(r, "invalid language file");
    if (none) LittleFS.remove("/lang.json");
    else if (!writeFile("/lang.json", b)) return sendErr(r, "save failed");
    lock(); langSum = none ? 0 : checksum(b); dataRev++; stateDirty = true; unlock();
    r->send(200, "application/json", String("{\"ok\":true,\"rev\":") + String(dataRev) + ",\"lang\":" + String(langSum) + "}");
  }, nullptr, collectBody);

  server.on("/api/update", HTTP_POST, otaDone, nullptr, otaBody);

  server.on("/api/restart", HTTP_POST, [](AsyncWebServerRequest *r) {
    if (!ours(r)) return;
    restartIn(800); sendOk(r);
  });

  server.on("/api/factory", HTTP_POST, [](AsyncWebServerRequest *r) {
    if (!ours(r)) return;
    LittleFS.remove("/config.json"); LittleFS.remove("/scenes.json"); LittleFS.remove("/shows.json");
    LittleFS.remove("/pads.json"); LittleFS.remove("/pals.json"); LittleFS.remove("/groups.json"); LittleFS.remove("/subs.json");
    LittleFS.remove("/tempo.txt"); LittleFS.remove("/last.json"); LittleFS.remove("/lang.json"); bpmSaveAt = 0;
    restartIn(800); sendOk(r);
  });

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.onNotFound([](AsyncWebServerRequest *r) { r->redirect("/"); });
  server.begin();
}

// ---------------------------------------------------------------- WiFi
void setupWifi() {
  WiFi.persistent(false);
  WiFi.setHostname(cfg.host.c_str());
  WiFi.mode(cfg.staSsid.length() ? WIFI_AP_STA : WIFI_AP);
  WiFi.softAP(cfg.apSsid.c_str(), cfg.apPass.length() ? cfg.apPass.c_str() : nullptr);
  WiFi.setSleep(false);                       // faster response to the phone
  if (cfg.staSsid.length()) WiFi.begin(cfg.staSsid.c_str(), cfg.staPass.c_str());
  if (MDNS.begin(cfg.host.c_str())) MDNS.addService("http", "tcp", 80);
  Serial.printf("AP: %s  ->  http://%s\n", cfg.apSsid.c_str(), WiFi.softAPIP().toString().c_str());
}

// ---------------------------------------------------------------- Status LED
bool fsError = false;

void statusLed(uint32_t now) {
  static uint32_t shown = 0xFFFFFFFF, look = 0;
  if (now - look < 50) return;
  look = now;
  bool show = playIdx >= 0, blink = (now / 500) & 1;
  uint32_t c = !cfg.led ? 0
             : fsError || (!isnan(chipTemp) && chipTemp >= 85) ? 0x200000   // red: the storage failed, or it is too hot
             : artActive() ? 0x181000                                       // yellow: Art-Net or sACN controls the lights
             : show ? (blink ? 0x100018 : 0)                                // blinking purple: a show is running
             : ws.count() ? 0x000020                                        // blue: a phone is connected
             : 0x001000;                                                    // green: ready
  if (c == shown) return;
  shown = c;
  for (uint8_t p : RGB_PINS) rgbLedWrite(p, c >> 16, c >> 8 & 255, c & 255);
}

// ---------------------------------------------------------------- setup / loop
void setup() {
  Serial.begin(115200);
  if (psramFound()) {
    heap_caps_malloc_extmem_enable(1024);     // larger blocks go to the 8 MB PSRAM, so many scenes do not use up the internal memory
    maxBody = 300000;
  }
  pinMode(DMX_DE_PIN, OUTPUT);
  digitalWrite(DMX_DE_PIN, HIGH);             // RS485 module always transmits
  mtx = xSemaphoreCreateMutex();

  if (!LittleFS.begin(true)) { fsError = true; Serial.println("LittleFS error!"); }
  loadLangSum();

  rawConfig = readFile("/config.json", DEFAULT_CONFIG);
  if (!parseConfig(rawConfig, cfg)) { rawConfig = DEFAULT_CONFIG; parseConfig(rawConfig, cfg); }
  rebuildChannelTables();
  rawScenes = readFile("/scenes.json", "[]");
  if (!parseScenes(rawScenes, scenes)) { rawScenes = "[]"; scenes.clear(); }
  rawShows = readFile("/shows.json", "[]");
  if (!parseShows(rawShows, shows)) { rawShows = "[]"; shows.clear(); }

  rawGroups = readFile("/groups.json", "[]");
  if (!isJsonArray(rawGroups)) rawGroups = "[]";
  rawPals = readFile("/pals.json", "[]");
  if (!parsePals(rawPals, pals)) { rawPals = "[]"; pals.clear(); }
  rawPads = readFile("/pads.json", "[]");
  if (!parsePads(rawPads, pads)) { rawPads = "[]"; pads.clear(); }

  rawSubs = readFile("/subs.json", "[]");
  if (!parseSubs(rawSubs, subs)) { rawSubs = "[]"; subs.clear(); }
  refreshSubs();

  float savedBpm = readFile("/tempo.txt", "120").toFloat();
  if (savedBpm >= 40 && savedBpm <= 240) bpm = savedBpm;

  dataRev = esp_random() >> 1;                // different after every start, so the phones load everything again
  applyDefaults();
  if (cfg.autoplay == LAST_STATE) restoreLast();
  else if (cfg.autoplay.length()) playShow(findShow(cfg.autoplay));

  xTaskCreatePinnedToCore(dmxTask, "dmx", 4096, nullptr, 5, nullptr, 1);

  setupWifi();
  setupHttp();
  setupIdeOta();
  Serial.println("BeamPad " FW_VERSION " ready.");
  Serial.println(FW_MARK);
}

void loop() {
  static uint32_t lastTick = 0, lastBcast = 0, lastClean = 0;
  uint32_t now = millis();

  if (now - lastTick >= 10) {
    lastTick = now;
    lock(); engineTick(); expireHeld(); unlock();
  }
  netPoll();
  if (bpmSaveAt && (int32_t)(now - bpmSaveAt) > 0) { bpmSaveAt = 0; writeFile("/tempo.txt", String(bpm, 1)); }
  keepLast(now);
  ideOtaPoll();

  // broadcast state at most 10x per second
  if (stateDirty && now - lastBcast >= 100) {
    stateDirty = false;
    lastDirty = true;
    lastBcast = now;
    if (ws.count()) ws.textAll(stateJson());
  }
  if (now - lastClean > 2000) { lastClean = now; ws.cleanupClients(); measure(); }

  statusLed(now);

  // Running fine for 10 s with WiFi and web server up: keep this version
  static bool good = false;
  if (!good && now > 10000) { good = true; markFirmwareGood(); }

  if (needRestart && (int32_t)(now - restartAt) > 0) ESP.restart();
  delay(1);
}
