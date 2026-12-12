#!/usr/bin/env bash
# regalo-donato: capturas SIMULADAS (en la PC) de las pantallas con el nombre y la versión nuevos: arranque, configuración de Wi-Fi,
# Acerca de (2 pantallas) y la página CUMPLE. Salen en docs/capturas/. Hay que haber compilado antes (build/out/VERSION da el id).
# Necesita un compilador C++ de PC (por defecto ziglang en /tmp/rd/zigpkg) y las fuentes C de u8g2 (arduino-user/libraries/U8g2).
set -euo pipefail
cd "$(cd "$(dirname "$0")/.." && pwd)"
ID="$(cut -d' ' -f2 build/out/VERSION)"; VER="$(cut -d' ' -f1 build/out/VERSION)"; VID="$VER ($ID)"
CXX="${CXX_HOST:-/tmp/rd/zigpkg/ziglang/zig}"
PY="${PYTHON:-/tmp/rd/py/cpython-3.12.16-linux-x86_64-gnu/bin/python3}"
U8="${U8G2_CLIB:-/tmp/rd/arduino-user/libraries/U8g2/src/clib}"
G=firmware/src/boards/touch349/gadget
W="$(mktemp -d)"; trap 'rm -rf "$W"' EXIT
mkdir -p "$W/o" "$W/ppm"
"$CXX" c++ -std=c++17 -O1 -Itools/test/stubs -I"$G" -DBOARD_TOUCH349 tools/test/cumple_host.cpp "$G/Cumple.cpp" "$G/Vfd.cpp" "$G/Theme.cpp" -o "$W/cumple_host"
for f in "$U8"/u8g2_*.c "$U8"/u8x8_*.c; do "$CXX" cc -c -O1 -I"$U8" "$f" -o "$W/o/$(basename "$f" .c).o"; done
"$CXX" c++ -std=c++17 -I"$U8" tools/test/pantallas_host.cpp "$W"/o/*.o -o "$W/pantallas_host"
"$W/pantallas_host" "$W/ppm" "$VID"
"$W/cumple_host" acerca "$W/ppm" "$VID"
"$W/cumple_host" render "$W/ppm"
mkdir -p docs/capturas
for f in "$W"/ppm/*.ppm; do
  b="$(basename "${f%.ppm}")"
  case "$b" in arranque|wifi-setup|*acerca*) o="placa-$b" ;; *) o="$b" ;; esac
  "$PY" -I tools/ppm2png.py "$f" "docs/capturas/$o.png"
done
echo "capturas para $VID en docs/capturas/: $(ls docs/capturas | wc -l) archivos"
