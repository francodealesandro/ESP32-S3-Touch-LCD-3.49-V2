// regalo-donato: modificado (español rioplatense, página CUMPLE, valores por defecto de Argentina) respecto de phosphor v2.0.3
#pragma once

#include <Arduino.h>

// build.sh passes the release tag (or git describe) as -DFW_VERSION; "dev" is what a build outside it reports.
#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif

// regalo-donato: id de compilación (commit corto) que pone tools/build-donato.sh con -DFW_BUILD; FW_ID es lo que se muestra.
#ifndef FW_BUILD
#define FW_BUILD "dev"
#endif
#define FW_ID FW_VERSION " (" FW_BUILD ")"

enum class Mode { Clock, Info, Message, Image, Aquarium, AquariumNight, Radio, Weather, Timer, Snow, Fire, Sea, Study, Wave, Lava, Hourglass, Settings, Tools, Play, App, Cumple };  // regalo-donato: Cumple al final para no mover los bits de los avisos

struct DeviceState {
  Mode mode = Mode::Clock;
  Mode home = Mode::Clock;        // where taps on a message or image and timeouts return
  String name;                    // hostname and mDNS name, e.g. phosphor-1a2b
  String message;
  String message_title;
  uint32_t mode_until_ms = 0;     // 0 = message/image stays until KEY
  uint8_t *image = nullptr;       // pushed image, board().frameBytes() in PSRAM
  bool dirty = true;              // full redraw requested
  bool inverted = false;          // light-on-dark theme (KEY double tap), kept in NVS
  float temp_c = NAN;
  float humi = NAN;
  float batt_v = 0;
  int batt_pct = -1;
  bool charging = false;          // on the charger (inferred from the battery voltage)
};

extern DeviceState state;
