#pragma once
#include <stdio.h>
#include <string>
#include "Arduino.h"
std::string hostFsPath(const char* p);
class File {
 public:
  File(FILE* f = nullptr) : f_(f) {}
  operator bool() const { return f_ != nullptr; }
  size_t write(const uint8_t* b, size_t n) { return fwrite(b, 1, n, f_); }
  size_t read(uint8_t* b, size_t n) { return fread(b, 1, n, f_); }
  size_t size() { long p = ftell(f_); fseek(f_, 0, SEEK_END); long s = ftell(f_); fseek(f_, p, SEEK_SET); return (size_t)s; }
  void close() { if (f_) fclose(f_); f_ = nullptr; }
 private:
  FILE* f_;
};
class LittleFSFS {
 public:
  bool begin(bool) { return true; }
  File open(const char* p, const char* m) { return File(fopen(hostFsPath(p).c_str(), m[0] == 'w' ? "wb" : "rb")); }
  bool remove(const char* p) { return ::remove(hostFsPath(p).c_str()) == 0; }
  bool rename(const char* a, const char* b) { return ::rename(hostFsPath(a).c_str(), hostFsPath(b).c_str()) == 0; }
};
extern LittleFSFS LittleFS;
