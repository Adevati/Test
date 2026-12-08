#pragma once
// Host stand-in for the ESP32 WebServer: a tiny one-request-at-a-time HTTP
// server on 127.0.0.1, so the real page can talk to the real hub.cpp.
#include <functional>
#include <map>
#include <string>
#include "Arduino.h"

class WebServer {
 public:
  typedef std::function<void(void)> Fn;
  typedef bool (*SimHook)(const std::string& path, std::map<std::string, std::string>& args, std::string* reply);
  explicit WebServer(int port) : port_(port) {}
  void on(const char* uri, Fn fn) { routes_[uri] = fn; }
  void onNotFound(Fn fn) { notFound_ = fn; }
  void begin();
  void handleClient();
  bool hasArg(const char* n) { return args_.count(n) > 0; }
  String arg(const char* n) { return args_.count(n) ? String(args_[n]) : String(); }
  void sendHeader(const char* n, const char* v) { headers_ += std::string(n) + ": " + v + "\r\n"; }
  void send(int code, const char* type = nullptr, const String& body = String()) {
    reply(code, type, body.c_str(), body.length());
  }
  void send_P(int code, const char* type, const char* data, size_t len) { reply(code, type, data, len); }
  static SimHook simHook;
  static int portOverride;

 private:
  void reply(int code, const char* type, const char* data, size_t len);
  int port_, lfd_ = -1, cfd_ = -1;
  std::map<std::string, Fn> routes_;
  Fn notFound_;
  std::map<std::string, std::string> args_;
  std::string headers_;
};
