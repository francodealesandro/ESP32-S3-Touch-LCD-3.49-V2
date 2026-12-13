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
// --- stubs para pruebas de BootGuard (no son parte del firmware) ---
#include <stdarg.h>
inline unsigned long &stub_millis() { static unsigned long m = 0; return m; }
inline unsigned long millis() { return stub_millis(); }
struct SerialStub { void begin(int) {} int printf(const char *f, ...) { va_list a; va_start(a, f); int n = vprintf(f, a); va_end(a); return n; } };
static SerialStub Serial;
