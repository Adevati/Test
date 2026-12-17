#pragma once
#include <map>
#include <string>
#include <vector>
#include "Arduino.h"
std::string hostFsPath(const char* p);
// Kept in DATA_DIR/prefs-<namespace>.bin, so a restart keeps the settings.
class Preferences {
 public:
  bool begin(const char* ns, bool = false) {
    path_ = hostFsPath((std::string("/prefs-") + ns + ".bin").c_str());
    FILE* f = fopen(path_.c_str(), "rb");
    if (!f) return true;
    uint32_t kl, vl;
    while (fread(&kl, 4, 1, f) == 1) {
      std::string k(kl, 0);
      if (fread(&k[0], 1, kl, f) != kl || fread(&vl, 4, 1, f) != 1) break;
      std::vector<uint8_t> v(vl);
      if (vl && fread(v.data(), 1, vl, f) != vl) break;
      m_[k] = v;
    }
    fclose(f);
    return true;
  }
  bool isKey(const char* k) { return m_.count(k) > 0; }
  size_t putBytes(const char* k, const void* v, size_t n) {
    m_[k].assign((const uint8_t*)v, (const uint8_t*)v + n);
    save();
    return n;
  }
  size_t getBytesLength(const char* k) { return m_.count(k) ? m_[k].size() : 0; }
  size_t getBytes(const char* k, void* v, size_t n) {
    if (!m_.count(k)) return 0;
    size_t c = m_[k].size() < n ? m_[k].size() : n;
    memcpy(v, m_[k].data(), c);
    return c;
  }
  size_t putUChar(const char* k, uint8_t v) { return putBytes(k, &v, 1); }
  uint8_t getUChar(const char* k, uint8_t d = 0) { uint8_t v = d; getBytes(k, &v, 1); return v; }
  size_t putUShort(const char* k, uint16_t v) { return putBytes(k, &v, 2); }
  uint16_t getUShort(const char* k, uint16_t d = 0) { uint16_t v = d; getBytes(k, &v, 2); return v; }
  size_t putBool(const char* k, bool v) { return putUChar(k, v); }
  bool getBool(const char* k, bool d = false) { return getUChar(k, d) != 0; }
  size_t putString(const char* k, const char* v) { return putBytes(k, v, strlen(v) + 1); }
  size_t getString(const char* k, char* v, size_t n) {
    if (!m_.count(k) || n == 0) return 0;
    size_t c = getBytes(k, v, n);
    v[n - 1] = 0;
    return c;
  }
 private:
  void save() {
    if (path_.empty()) return;
    FILE* f = fopen(path_.c_str(), "wb");
    if (!f) return;
    for (auto& e : m_) {
      uint32_t kl = (uint32_t)e.first.size(), vl = (uint32_t)e.second.size();
      fwrite(&kl, 4, 1, f); fwrite(e.first.data(), 1, kl, f);
      fwrite(&vl, 4, 1, f); fwrite(e.second.data(), 1, vl, f);
    }
    fclose(f);
  }
  std::string path_;
  std::map<std::string, std::vector<uint8_t>> m_;
};
