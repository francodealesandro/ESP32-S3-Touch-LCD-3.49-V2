#pragma once
#include <Arduino.h>
class Preferences {
 public:
  bool begin(const char *, bool = false) { return true; }
  bool isKey(const char *) { return false; }
  void putString(const char *, const char *) {}
  String getString(const char *, const char *d) { return d; }
  void putBool(const char *, bool) {}
  bool getBool(const char *, bool d) { return d; }
  uint8_t getUChar(const char *, uint8_t d) { return d; }
  void remove(const char *) {}
};
