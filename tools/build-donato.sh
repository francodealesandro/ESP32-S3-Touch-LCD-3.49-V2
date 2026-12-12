#!/usr/bin/env bash
# regalo-donato: compila la versión Custom para la Waveshare ESP32-S3-Touch-LCD-3.49 (V2) y deja las partes de flash
# en build/out/ (mismos nombres y direcciones que el release de phosphor). Variante en español de ../build.sh.
#
#   tools/build-donato.sh v1.0.0
#
# Toolchain (ver ESTADO.md): arduino-cli con config en $ARDUINO_CFG (por defecto /tmp/rd/arduino-cli.yaml),
# core esp32:esp32@3.3.12, U8g2 2.36.18, WiFiManager 2.0.17, SensorLib 0.3.1; Python 3 para tools/pack_assets.py.
set -euo pipefail
cd "$(cd "$(dirname "$0")/.." && pwd)"

VERSION="${1:?uso: tools/build-donato.sh vX.Y.Z}"
[[ "$VERSION" =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo "La versión tiene que ser vX.Y.Z (el aviso de actualización la compara)"; exit 1; }

# Id de compilación = commit corto del código que se compila: se muestra en la placa (Acerca de, arranque, /status) y en la página.
# Se niega a compilar con cambios sin commitear en el firmware, para que el id diga la verdad (ALLOW_DIRTY=1 agrega -dirty).
BUILD_ID="$(git rev-parse --short=7 HEAD)"
if [ -n "$(git status --porcelain -- firmware assets libraries tools/pack_assets.py)" ]; then
  [ "${ALLOW_DIRTY:-}" = 1 ] || { echo "Hay cambios sin commitear en el firmware: commitear primero (o ALLOW_DIRTY=1 para una prueba)." >&2; exit 1; }
  BUILD_ID="${BUILD_ID}-dirty"
fi

ARDUINO_CLI="${ARDUINO_CLI:-/tmp/rd/tools/arduino-cli}"
ARDUINO_CFG="${ARDUINO_CFG:-/tmp/rd/arduino-cli.yaml}"
PYTHON="${PYTHON:-/tmp/rd/py/cpython-3.12.16-linux-x86_64-gnu/bin/python3}"
FQBN="esp32:esp32:esp32s3:FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=opi,CDCOnBoot=cdc"
APP_MAX=4718592
DEFINES="-DBOARD_TOUCH349 -DAUDIO_NO_FLAC -DAUDIO_NO_OPUS -DAUDIO_NO_VORBIS"
BUILD="build"

"$ARDUINO_CLI" --config-file "$ARDUINO_CFG" compile --fqbn "$FQBN" \
  --libraries libraries \
  --build-property "compiler.c.extra_flags=${DEFINES}" \
  --build-property "compiler.cpp.extra_flags=${DEFINES} -DFW_VERSION=\"${VERSION}\" -DFW_BUILD=\"${BUILD_ID}\"" \
  --build-property "upload.maximum_size=${APP_MAX}" \
  --build-path "$BUILD" firmware

"$PYTHON" tools/pack_assets.py assets "$BUILD/assets.bin" "$VERSION"

DATA="$("$ARDUINO_CLI" --config-file "$ARDUINO_CFG" config get directories.data)"
BOOT_APP0="$(find "$DATA/packages/esp32/hardware/esp32" -name boot_app0.bin | head -1)"
mkdir -p "$BUILD/out"
cp "$BUILD/firmware.ino.bootloader.bin" "$BUILD/out/bootloader.bin"
cp "$BUILD/firmware.ino.partitions.bin" "$BUILD/out/partitions.bin"
cp "$BOOT_APP0" "$BUILD/out/boot_app0.bin"
cp "$BUILD/firmware.ino.bin" "$BUILD/out/phosphor.bin"
cp "$BUILD/assets.bin" "$BUILD/out/assets.bin"
printf "%s %s\n" "$VERSION" "$BUILD_ID" > "$BUILD/out/VERSION"  # versión e id de compilación (no se publica)
(cd "$BUILD/out" && sha256sum *.bin | tee SHA256SUMS.txt)
echo "Versión: $VERSION ($BUILD_ID) -> $BUILD/out/"
