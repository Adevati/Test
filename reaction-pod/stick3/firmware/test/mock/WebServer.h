#pragma once
#include "Arduino.h"
enum HTTPMethod { HTTP_ANY, HTTP_GET, HTTP_POST };
class WebServer {
  public:
    typedef std::function<void(void)> THandlerFunction;
    explicit WebServer(int port = 80);
    void begin();
    void handleClient();
    WebServer &on(const char *uri, HTTPMethod method, THandlerFunction fn);
    void onNotFound(THandlerFunction fn);
    String arg(const char *name) const;
    bool hasArg(const char *name) const;
    void send(int code, const char *content_type = NULL, const String &content = String(""));
    void send(int code, const char *content_type, const char *content);
};
