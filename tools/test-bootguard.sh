#!/usr/bin/env bash
# regalo-donato: prueba en la PC del modo seguro (BootGuard). Uso: tools/test-bootguard.sh
set -euo pipefail
cd "$(cd "$(dirname "$0")/.." && pwd)"
CXX="${CXX_HOST:-/tmp/rd/zigpkg/ziglang/zig}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
"$CXX" c++ -std=c++17 -Itools/test/stubs -Ifirmware/src/core -DBOARD_TOUCH349 tools/test/bootguard_host.cpp firmware/src/core/BootGuard.cpp -o "$T/bg"
"$T/bg" | grep -vE "^\[boot|^$" 
