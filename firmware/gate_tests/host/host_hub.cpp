// Runs the real finish-gate code (Gate/hub.cpp + core.cpp) on a PC, with the
// radio, LiDAR and Wi-Fi faked, and one simulated START gate. The tablet page
// is served on http://127.0.0.1:PORT exactly as the ESP32 would serve it.
//   ./host_hub PORT DATA_DIR
// Test hooks: /sim?x=start | finish | dupstart | block | clear | drop | info
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <chrono>
#include <deque>
#include <thread>

#include "Arduino.h"
#include "LittleFS.h"
#include "Preferences.h"
#include "WebServer.h"
#include "WiFi.h"
#include "config.h"
#include "core.h"
#include "esp_timer.h"
#include "hub.h"
#include "protocol.h"
#include "radio.h"
#include "sensor.h"

HardwareSerial Serial, Serial2;
WiFiClass WiFi;
LittleFSFS LittleFS;
EspClass ESP;
static std::string fsDir = "/tmp";
static const auto kT0 = std::chrono::steady_clock::now();

int64_t esp_timer_get_time() {
  return 1000000 + std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - kT0).count();
}
void delay(uint32_t ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
void EspClass::restart() {
  fprintf(stderr, "RESTART requested\n");
  exit(3);
}
std::string hostFsPath(const char* p) { return fsDir + p; }

// ---- simulated START gate ----
static std::deque<RxItem> rxq;
struct SimNode {
  uint32_t id = 0xD4E5F6;
  uint8_t role = ROLE_NONE;
  uint16_t range = 200;
  bool blocked = false, online = true;
  uint16_t seq = 0;
  int acks = 0, configs = 0;
  Packet lastEvent{};
  void inject(const Packet& p) { rxq.push_back(RxItem{p, esp_timer_get_time()}); }
  Packet make(uint8_t type) {
    Packet p;
    memset(&p, 0, sizeof(p));
    p.magic = GT_MAGIC; p.version = GT_VERSION; p.netId = NETWORK_ID; p.type = type; p.nodeId = id; p.role = role;
    return p;
  }
  void status() {
    Packet p = make(MSG_STATUS);
    p.flags = SF_LIDAR_OK | SF_LINKED | (blocked ? SF_BLOCKED : 0);
    p.distCm = blocked ? 150 : 0;
    p.rangeCm = range;
    p.amp = blocked ? 900 : 0;
    inject(p);
  }
  void event(int64_t ageUs) {
    Packet p = make(MSG_EVENT);
    p.seq = ++seq;
    p.value = (uint32_t)ageUs;
    lastEvent = p;
    inject(p);
  }
  void fromHub(const Packet& p) {
    if (p.type == MSG_CONFIG && p.nodeId == id) { role = p.role; range = p.rangeCm; ++configs; }
    if (p.type == MSG_ACK && p.nodeId == id) ++acks;
  }
} simNode;

// ---- fake radio ----
bool radio::begin(bool) { return true; }
void radio::prepare(Packet& p, uint8_t type) {
  memset(&p, 0, sizeof(p));
  p.magic = GT_MAGIC; p.version = GT_VERSION; p.netId = NETWORK_ID; p.type = type; p.nodeId = nodeId();
}
bool radio::send(const Packet& p) { simNode.fromHub(p); return true; }
bool radio::receive(RxItem* out) {
  if (rxq.empty()) return false;
  *out = rxq.front();
  rxq.pop_front();
  return true;
}
uint32_t radio::nodeId() { return 0xA1B2C3; }

// ---- fake LiDAR on the finish gate ----
static std::deque<int64_t> breaks;
static uint16_t sRange = 200;
void sensor::begin(uint16_t r) { sRange = r; }
void sensor::setRange(uint16_t cm) { sRange = cm; }
uint16_t sensor::range() { return sRange; }
bool sensor::popBreak(int64_t* t) {
  if (breaks.empty()) return false;
  *t = breaks.front();
  breaks.pop_front();
  return true;
}
bool sensor::blocked() { return false; }
uint16_t sensor::distCm() { return 0; }
uint16_t sensor::amp() { return 0; }
bool sensor::lidarOk() { return true; }

static bool sim(const std::string& path, std::map<std::string, std::string>& a, std::string* reply) {
  if (path != "/sim") return false;
  const std::string x = a["x"];
  const int64_t t = esp_timer_get_time();
  if (x == "start") simNode.event(2000);                      // start beam broke 2 ms ago
  else if (x == "dupstart") simNode.inject(simNode.lastEvent);
  else if (x == "finish") breaks.push_back(t);
  else if (x == "block") simNode.blocked = true;
  else if (x == "clear") simNode.blocked = false;
  else if (x == "drop") simNode.online = false;
  char b[160];
  snprintf(b, sizeof(b), "{\"role\":%u,\"range\":%u,\"acks\":%d,\"configs\":%d}", simNode.role, simNode.range,
           simNode.acks, simNode.configs);
  *reply = b;
  return true;
}

// ---- WebServer stand-in ----
WebServer::SimHook WebServer::simHook = sim;
int WebServer::portOverride = 8766;

void WebServer::begin() {
  lfd_ = socket(AF_INET, SOCK_STREAM, 0);
  int one = 1;
  setsockopt(lfd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
  sockaddr_in a{};
  a.sin_family = AF_INET;
  a.sin_port = htons((uint16_t)portOverride);
  a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(lfd_, (sockaddr*)&a, sizeof(a)) != 0 || listen(lfd_, 16) != 0) { perror("bind"); exit(1); }
  fcntl(lfd_, F_SETFL, O_NONBLOCK);
}

static int unhex(char c) { return c <= '9' ? c - '0' : (c | 32) - 'a' + 10; }
static std::string urldecode(const std::string& s) {
  std::string o;
  for (size_t i = 0; i < s.size(); ++i) {
    if (s[i] == '+') o += ' ';
    else if (s[i] == '%' && i + 2 < s.size()) { o += (char)(unhex(s[i + 1]) * 16 + unhex(s[i + 2])); i += 2; }
    else o += s[i];
  }
  return o;
}

void WebServer::handleClient() {
  cfd_ = accept(lfd_, nullptr, nullptr);
  if (cfd_ < 0) return;
  std::string req;
  char buf[2048];
  while (req.find("\r\n\r\n") == std::string::npos) {
    ssize_t n = recv(cfd_, buf, sizeof(buf), 0);
    if (n <= 0) break;
    req.append(buf, (size_t)n);
  }
  const size_t sp1 = req.find(' '), sp2 = req.find(' ', sp1 + 1);
  std::string target = sp1 == std::string::npos ? "/" : req.substr(sp1 + 1, sp2 - sp1 - 1);
  std::string path = target, query;
  const size_t qm = target.find('?');
  if (qm != std::string::npos) { path = target.substr(0, qm); query = target.substr(qm + 1); }
  args_.clear();
  headers_.clear();
  size_t pos = 0;
  while (pos < query.size()) {
    size_t amp = query.find('&', pos);
    if (amp == std::string::npos) amp = query.size();
    const std::string kv = query.substr(pos, amp - pos);
    const size_t eq = kv.find('=');
    if (eq == std::string::npos) args_[urldecode(kv)] = "";
    else args_[urldecode(kv.substr(0, eq))] = urldecode(kv.substr(eq + 1));
    pos = amp + 1;
  }
  std::string simReply;
  if (simHook && simHook(path, args_, &simReply)) reply(200, "application/json", simReply.c_str(), simReply.size());
  else if (routes_.count(path)) routes_[path]();
  else if (notFound_) notFound_();
  if (cfd_ >= 0) { close(cfd_); cfd_ = -1; }
}

void WebServer::reply(int code, const char* type, const char* data, size_t len) {
  if (cfd_ < 0) return;
  std::string h = "HTTP/1.1 " + std::to_string(code) + " X\r\nConnection: close\r\nContent-Length: " +
                  std::to_string(len) + "\r\n" + headers_;
  if (type) h += std::string("Content-Type: ") + type + "\r\n";
  h += "\r\n";

  ::send(cfd_, h.data(), h.size(), MSG_NOSIGNAL);
  size_t off = 0;
  while (off < len) {
    ssize_t n = ::send(cfd_, data + off, len - off, MSG_NOSIGNAL);
    if (n <= 0) break;
    off += (size_t)n;
  }
  close(cfd_);
  cfd_ = -1;
}

int main(int argc, char** argv) {
  if (argc > 1) WebServer::portOverride = atoi(argv[1]);
  if (argc > 2) fsDir = argv[2];
  static Preferences gatePrefs;
  hub::begin(&gatePrefs, 200);
  int64_t lastStatus = 0;
  for (;;) {
    const int64_t t = esp_timer_get_time();
    if (simNode.online && t - lastStatus > 200000) { simNode.status(); lastStatus = t; }
    hub::loop();
  }
}
