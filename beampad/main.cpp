// BeamPad – ESP32 based DMX512 controller with a phone-friendly web UI.
//
// - DMX output on UART2 (TX = GPIO17) through a 3.3 V RS485 module (MAX3485)
// - WiFi: own access point (AP) + optionally joins the home WiFi as well
// - Web UI (index_html.h), WebSocket for live control
// - Scenes and shows stored in flash (LittleFS), playback without a phone, autoplay on boot
// - Firmware update over WiFi (OTA) from the web UI or the Arduino IDE, with rollback if the new version does not start
// - Optional Art-Net input (so QLC+ can control it over WiFi)

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>
#include <LittleFS.h>
#include <ArduinoJson.h>   // must come before ESPAsyncWebServer, otherwise the library resolver misses it
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <vector>
#include "index_html.h"

// ---------------------------------------------------------------- Pinout
#define DMX_TX_PIN 17   // -> RS485 module DI (on EN/RXD/TXD-labelled modules: RXD)
#define DMX_RX_PIN 16   // unused (module RO pin, no need to connect)
#define DMX_DE_PIN 4    // -> RS485 module DE + RE tied together (or EN). HIGH = transmit
#ifndef LED_PIN
#if CONFIG_IDF_TARGET_ESP32
#define LED_PIN    2    // blue LED on most classic ESP32 DevKits
#else
#define LED_PIN    -1   // S3: the board has an RGB LED, not used
#endif
#endif

#define MAXCH 32        // max channels per fixture
#define MAXFIX 16       // max fixtures
#define MAXV 512        // max channels of all fixtures together
#define FW_VERSION "1.7.0"
// The web UI looks for this marker in a .bin file to check that it is BeamPad for the right chip
static const char FW_MARK[] = "BEAMPAD-FW|" FW_VERSION "|" CONFIG_IDF_TARGET "|";

// ---------------------------------------------------------------- Data structures
struct Channel { String name; String type; uint8_t def; bool fade; };
struct Fixture { String name; uint16_t start; std::vector<Channel> ch; uint16_t off; };
struct Scene   { String id; String name; std::vector<int16_t> v; };   // -1 = not stored (use default), -2 = end of fixture
struct Step    { String sceneId; uint32_t fade; uint32_t hold; };
struct Show    { String id; String name; bool loop; std::vector<Step> steps; };

struct Config {
  std::vector<Fixture> fx;
  uint16_t total = 0;          // total channel count (length of the flat val[] array)
  String autoplay;
  bool artnet = false;
  uint16_t artnetUni = 0;
  String apSsid = "BeamPad";
  String apPass = "beampad123";
  String staSsid, staPass;
  String host = "beampad";
} cfg;

std::vector<Scene> scenes;
std::vector<Show> shows;
String rawConfig, rawScenes = "[]", rawShows = "[]";

// ---------------------------------------------------------------- Live state
SemaphoreHandle_t mtx;
uint8_t val[MAXV];             // all fixtures' channel values back to back (fixture.off + channel)
float   fadeFrom[MAXV];
uint8_t fadeTo[MAXV];
bool    chFade[MAXV];
bool    chLight[MAXV];             // light-emitting channel (dimmer, colors, laser) – blackout zeroes only these
uint8_t chDef[MAXV];
uint32_t fadeStart = 0, fadeLen = 0;
bool fading = false;
bool blackout = false;

int playIdx = -1;              // running show (-1 = none)
int stepIdx = 0;
bool inHold = false;
uint32_t phaseStart = 0;

uint8_t dmxOut[513];           // [0] = start code, [1..512] = channels
uint8_t artBuf[512];
volatile uint32_t artLast = 0;
volatile bool stateDirty = true;
bool needRestart = false;
uint32_t restartAt = 0;
volatile bool otaRunning = false;   // DMX output pauses while the flash is being written

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
WiFiUDP udp;

static inline void lock()   { xSemaphoreTake(mtx, portMAX_DELAY); }
static inline void unlock() { xSemaphoreGive(mtx); }

// ---------------------------------------------------------------- Default fixture ("super mini moving head", 13 channels, per its manual)
const char *DEFAULT_CONFIG = R"JSON({
 "ver":2,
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
 "artnet":false,"artnetUni":0,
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
  size_t n = f.print(s);
  f.close();
  if (n != s.length()) { LittleFS.remove(tmp); return false; }
  LittleFS.remove(path);
  return LittleFS.rename(tmp, path);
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
    for (JsonObject o : f["channels"].as<JsonArray>()) {
      if (fx.ch.size() >= MAXCH || c.total + fx.ch.size() >= MAXV) break;
      fx.ch.push_back({ String((const char *)(o["name"] | "")), String((const char *)(o["type"] | "generic")),
                        (uint8_t)constrain((int)(o["def"] | 0), 0, 255), (bool)(o["fade"] | true) });
    }
    if (fx.ch.empty()) continue;
    fx.off = c.total;
    c.total += fx.ch.size();
    c.fx.push_back(fx);
  }
  if (c.fx.empty()) return false;
  c.autoplay  = (const char *)(d["autoplay"] | "");
  c.artnet    = d["artnet"] | false;
  c.artnetUni = constrain((int)(d["artnetUni"] | 0), 0, 32767);
  c.apSsid    = (const char *)(d["apSsid"] | "BeamPad");
  c.apPass    = (const char *)(d["apPass"] | "beampad123");
  c.staSsid   = (const char *)(d["staSsid"] | "");
  c.staPass   = (const char *)(d["staPass"] | "");
  c.host      = (const char *)(d["host"] | "beampad");
  if (c.apSsid.isEmpty()) c.apSsid = "BeamPad";
  if (c.apPass.length() > 0 && c.apPass.length() < 8) c.apPass = "beampad123"; // WPA2 needs at least 8 characters
  if (c.host.isEmpty()) c.host = "beampad";
  return true;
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
                           (uint32_t)constrain((long)(st["hold"] | 2000L), 0L, 3600000L) });
    }
    if (sh.id.length()) out.push_back(sh);
  }
  return true;
}

int findScene(const String &id) { for (size_t i = 0; i < scenes.size(); i++) if (scenes[i].id == id) return i; return -1; }
int findShow(const String &id)  { for (size_t i = 0; i < shows.size(); i++)  if (shows[i].id == id)  return i; return -1; }

// ---------------------------------------------------------------- Fades / playback (call with mtx held)
void rebuildChannelTables() {
  for (auto &f : cfg.fx)
    for (size_t i = 0; i < f.ch.size(); i++) {
      const String &t = f.ch[i].type;
      chFade[f.off + i] = f.ch[i].fade;
      chDef[f.off + i] = f.ch[i].def;
      chLight[f.off + i] = t == "dimmer" || t == "red" || t == "green" || t == "blue" || t == "white" ||
                           t == "amber" || t == "uv" || t == "laser";
    }
}

void startFade(const uint8_t *target, uint32_t ms) {
  for (size_t i = 0; i < cfg.total; i++) {
    fadeFrom[i] = val[i];
    fadeTo[i] = target[i];
    if (!chFade[i] || ms == 0) val[i] = target[i];   // non-fading channels jump immediately
  }
  fadeStart = millis();
  fadeLen = ms;
  fading = ms > 0;
  stateDirty = true;
}

void stopShow() { playIdx = -1; }

// Scene -> flat target values. Maps the scene's per-fixture arrays onto the current fixtures;
// anything missing (e.g. a fixture added later) gets its default value.
void startScene(int si, uint32_t ms) {
  static uint8_t t[MAXV];
  for (size_t i = 0; i < cfg.total; i++) t[i] = chDef[i];
  const std::vector<int16_t> &v = scenes[si].v;
  size_t fi = 0, ci = 0;
  for (int16_t x : v) {
    if (x == -2) { fi++; ci = 0; continue; }
    if (fi < cfg.fx.size() && ci < cfg.fx[fi].ch.size() && x >= 0) t[cfg.fx[fi].off + ci] = x;
    ci++;
  }
  startFade(t, ms);
}

void beginStep() {
  Show &sh = shows[playIdx];
  if (sh.steps.empty()) { stopShow(); return; }
  Step &st = sh.steps[stepIdx];
  int si = findScene(st.sceneId);
  if (si >= 0) startScene(si, st.fade);
  inHold = false;
  phaseStart = millis();
  stateDirty = true;
}

void playShow(int idx) {
  if (idx < 0 || idx >= (int)shows.size() || shows[idx].steps.empty()) return;
  playIdx = idx;
  stepIdx = 0;
  beginStep();
}

void engineTick() {
  uint32_t now = millis();
  if (fading) {
    float t = fadeLen ? (float)(now - fadeStart) / fadeLen : 1.0f;
    if (t >= 1.0f) { t = 1.0f; fading = false; }
    for (size_t i = 0; i < cfg.total; i++)
      if (chFade[i]) val[i] = (uint8_t)lroundf(fadeFrom[i] + (fadeTo[i] - fadeFrom[i]) * t);
    stateDirty = true;
  }
  if (playIdx >= 0) {
    Show &sh = shows[playIdx];
    Step &st = sh.steps[stepIdx];
    if (!inHold && now - phaseStart >= st.fade) { inHold = true; phaseStart = now; }
    else if (inHold && now - phaseStart >= st.hold) {
      stepIdx++;
      if (stepIdx >= (int)sh.steps.size()) {
        if (sh.loop) stepIdx = 0; else { stopShow(); stateDirty = true; return; }
      }
      beginStep();
    }
  }
}

void applyDefaults() { startFade(chDef, 0); }

// ---------------------------------------------------------------- DMX output (separate FreeRTOS task)
void buildFrame() {
  uint8_t frame[513];
  frame[0] = 0;
  bool art = cfg.artnet && artLast && (millis() - artLast < 3000);
  if (art) {
    memcpy(frame + 1, artBuf, 512);
  } else {
    memset(frame + 1, 0, 512);
    lock();
    // Blackout: only light-emitting channels go to 0, the head does not move
    for (auto &f : cfg.fx)
      for (size_t i = 0; i < f.ch.size(); i++) {
        int a = f.start + i;            // 1-based DMX address
        if (a >= 1 && a <= 512) frame[a] = (blackout && chLight[f.off + i]) ? 0 : val[f.off + i];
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
    vTaskDelay(pdMS_TO_TICKS(4));        // roughly 35 refreshes per second
  }
}

// ---------------------------------------------------------------- Art-Net input
void artnetPoll() {
  int n = udp.parsePacket();
  while (n > 0) {
    uint8_t p[18 + 512];
    int len = udp.read(p, sizeof(p));
    if (len >= 18 && memcmp(p, "Art-Net", 8) == 0 && p[8] == 0x00 && p[9] == 0x50) {
      uint16_t uni = p[14] | (p[15] << 8);
      uint16_t dl = (p[16] << 8) | p[17];
      if (uni == cfg.artnetUni && cfg.artnet) {
        dl = min<int>(dl, min(512, len - 18));
        memcpy(artBuf, p + 18, dl);
        if (dl < 512) memset(artBuf + dl, 0, 512 - dl);
        if (!artLast || millis() - artLast > 3000) stateDirty = true;
        artLast = millis();
      }
    }
    n = udp.parsePacket();
  }
}

// ---------------------------------------------------------------- State broadcast to the phone(s)
String stateJson() {
  JsonDocument d;
  d["t"] = "state";
  JsonArray v = d["v"].to<JsonArray>();
  lock();
  for (size_t i = 0; i < cfg.total; i++) v.add(val[i]);
  if (playIdx >= 0) { d["play"] = shows[playIdx].id; d["step"] = stepIdx; }
  else d["play"] = nullptr;
  d["bo"] = blackout;
  unlock();
  d["art"] = cfg.artnet && artLast && (millis() - artLast < 3000);
  String s;
  serializeJson(d, s);
  return s;
}

void handleWsMessage(AsyncWebSocketClient *client, const char *data, size_t len) {
  JsonDocument d;
  if (deserializeJson(d, data, len)) return;
  String c = d["c"] | "";
  lock();
  if (c == "set") {                         // {"c":"set","v":{"5":255,"7":10}}
    stopShow();
    fading = false;
    for (JsonPair kv : d["v"].as<JsonObject>()) {
      int i = atoi(kv.key().c_str());
      if (i >= 0 && i < (int)cfg.total) val[i] = constrain(kv.value().as<int>(), 0, 255);
    }
    stateDirty = true;
  } else if (c == "all") {                  // {"c":"all","v":[...],"fade":0}
    stopShow();
    static uint8_t t[MAXV];
    memcpy(t, val, MAXV);
    int i = 0;
    for (JsonVariant x : d["v"].as<JsonArray>()) { if (i >= (int)cfg.total) break; t[i++] = constrain(x.as<int>(), 0, 255); }
    startFade(t, d["fade"] | 0);
  } else if (c == "scene") {                // {"c":"scene","id":"...","fade":1000}
    int si = findScene(d["id"] | "");
    if (si >= 0) { stopShow(); startScene(si, d["fade"] | 0); }
  } else if (c == "play") {
    playShow(findShow(d["id"] | ""));
  } else if (c == "stop") {
    stopShow(); stateDirty = true;
  } else if (c == "blackout") {
    blackout = d["on"] | false; stateDirty = true;
  } else if (c == "defaults") {
    stopShow(); applyDefaults();
  }
  unlock();
}

void onWsEvent(AsyncWebSocket *srv, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    client->text(stateJson());
  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT)
      handleWsMessage(client, (const char *)data, len);
  }
}

// ---------------------------------------------------------------- HTTP
// Collect the POST body into a malloc'd buffer (the library frees it with free()).
void collectBody(AsyncWebServerRequest *r, uint8_t *data, size_t len, size_t index, size_t total) {
  if (total > 60000) return;
  if (index == 0) { r->_tempObject = malloc(total + 1); if (r->_tempObject) ((char *)r->_tempObject)[total] = 0; }
  if (r->_tempObject) memcpy((char *)r->_tempObject + index, data, len);
}

String bodyOf(AsyncWebServerRequest *r) { return r->_tempObject ? String((const char *)r->_tempObject) : String(); }

void sendOk(AsyncWebServerRequest *r) { r->send(200, "application/json", "{\"ok\":true}"); }
void sendErr(AsyncWebServerRequest *r, const char *m) { r->send(400, "application/json", String("{\"ok\":false,\"err\":\"") + m + "\"}"); }

String dataJson() {
  String s = "{\"fw\":\"" FW_VERSION "\",\"config\":";
  s += rawConfig; s += ",\"scenes\":"; s += rawScenes; s += ",\"shows\":"; s += rawShows;
  s += ",\"ip\":\""; s += WiFi.localIP().toString(); s += "\",\"sta\":"; s += (WiFi.status() == WL_CONNECTED ? "true" : "false");
  const esp_partition_t *p = esp_ota_get_next_update_partition(nullptr);
  s += ",\"chip\":\"" CONFIG_IDF_TARGET "\",\"otaMax\":"; s += p ? (uint32_t)p->size : 0;
  s += "}";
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
    // The custom header keeps other web sites from posting firmware through the phone's browser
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
  if (!otaErr.length()) { needRestart = true; restartAt = millis() + 1000; return sendOk(r); }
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

  server.on("/api/config", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b = bodyOf(r);
    Config c;
    if (!parseConfig(b, c)) return sendErr(r, "invalid config");
    bool wifiChanged = c.apSsid != cfg.apSsid || c.apPass != cfg.apPass || c.staSsid != cfg.staSsid ||
                       c.staPass != cfg.staPass || c.host != cfg.host;
    bool artChanged = c.artnet != cfg.artnet;
    if (!writeFile("/config.json", b)) return sendErr(r, "save failed");
    lock();
    size_t oldN = cfg.total;
    stopShow();
    cfg = c; rawConfig = b;
    rebuildChannelTables();
    for (size_t i = oldN; i < cfg.total; i++) val[i] = chDef[i];
    fading = false;
    stateDirty = true;
    unlock();
    if (artChanged) { if (cfg.artnet) udp.begin(6454); else udp.stop(); }
    if (wifiChanged) { needRestart = true; restartAt = millis() + 1500; }
    r->send(200, "application/json", wifiChanged ? "{\"ok\":true,\"restart\":true}" : "{\"ok\":true}");
  }, nullptr, collectBody);

  server.on("/api/scenes", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b = bodyOf(r);
    std::vector<Scene> v;
    if (!parseScenes(b, v)) return sendErr(r, "invalid scenes");
    if (!writeFile("/scenes.json", b)) return sendErr(r, "save failed");
    lock(); stopShow(); scenes = v; rawScenes = b; stateDirty = true; unlock();
    sendOk(r);
  }, nullptr, collectBody);

  server.on("/api/shows", HTTP_POST, [](AsyncWebServerRequest *r) {
    String b = bodyOf(r);
    std::vector<Show> v;
    if (!parseShows(b, v)) return sendErr(r, "invalid shows");
    if (!writeFile("/shows.json", b)) return sendErr(r, "save failed");
    lock(); stopShow(); shows = v; rawShows = b; stateDirty = true; unlock();
    sendOk(r);
  }, nullptr, collectBody);

  server.on("/api/update", HTTP_POST, otaDone, nullptr, otaBody);

  server.on("/api/restart", HTTP_POST, [](AsyncWebServerRequest *r) {
    needRestart = true; restartAt = millis() + 800; sendOk(r);
  });

  server.on("/api/factory", HTTP_POST, [](AsyncWebServerRequest *r) {
    LittleFS.remove("/config.json"); LittleFS.remove("/scenes.json"); LittleFS.remove("/shows.json");
    needRestart = true; restartAt = millis() + 800; sendOk(r);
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

// ---------------------------------------------------------------- setup / loop
void setup() {
  Serial.begin(115200);
  if (LED_PIN >= 0) pinMode(LED_PIN, OUTPUT);
  pinMode(DMX_DE_PIN, OUTPUT);
  digitalWrite(DMX_DE_PIN, HIGH);             // RS485 module always transmits
  mtx = xSemaphoreCreateMutex();

  if (!LittleFS.begin(true)) Serial.println("LittleFS hiba!");

  rawConfig = readFile("/config.json", DEFAULT_CONFIG);
  if (!parseConfig(rawConfig, cfg)) { rawConfig = DEFAULT_CONFIG; parseConfig(rawConfig, cfg); }
  rebuildChannelTables();
  rawScenes = readFile("/scenes.json", "[]");
  if (!parseScenes(rawScenes, scenes)) { rawScenes = "[]"; scenes.clear(); }
  rawShows = readFile("/shows.json", "[]");
  if (!parseShows(rawShows, shows)) { rawShows = "[]"; shows.clear(); }

  applyDefaults();
  if (cfg.autoplay.length()) playShow(findShow(cfg.autoplay));

  xTaskCreatePinnedToCore(dmxTask, "dmx", 4096, nullptr, 5, nullptr, 1);

  setupWifi();
  if (cfg.artnet) udp.begin(6454);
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
    lock(); engineTick(); unlock();
  }
  if (cfg.artnet) artnetPoll();
  ideOtaPoll();

  // broadcast state at most 10x per second
  if (stateDirty && now - lastBcast >= 100) {
    stateDirty = false;
    lastBcast = now;
    if (ws.count()) ws.textAll(stateJson());
  }
  if (now - lastClean > 2000) { lastClean = now; ws.cleanupClients(); }

  // LED: blinks while a show runs; on while a phone is connected
  if (LED_PIN >= 0) digitalWrite(LED_PIN, playIdx >= 0 ? ((now / 250) & 1) : (ws.count() > 0));

  // Running fine for 10 s with WiFi and web server up: keep this version
  static bool good = false;
  if (!good && now > 10000) { good = true; markFirmwareGood(); }

  if (needRestart && (int32_t)(now - restartAt) > 0) ESP.restart();
  delay(1);
}
