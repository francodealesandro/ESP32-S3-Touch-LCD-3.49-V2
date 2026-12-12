// regalo-donato: stub mínimo de Arduino.h para compilar el kit gráfico y los tests en la PC (no es parte del firmware).
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <string>
#include <algorithm>
using std::min; using std::max;
#define constrain(x, a, b) ((x) < (a) ? (a) : ((x) > (b) ? (b) : (x)))
inline bool isDigit(char c) { return c >= '0' && c <= '9'; }
class String : public std::string {
 public:
  String() {}
  String(const char *s) : std::string(s) {}
  String(const std::string &s) : std::string(s) {}
  void toLowerCase() { for (auto &c : *this) c = tolower(c); }
  int toInt() const { return atoi(c_str()); }
  unsigned length() const { return size(); }
};
