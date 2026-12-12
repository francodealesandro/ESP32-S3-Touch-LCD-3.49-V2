#!/usr/bin/env bash
# regalo-donato: pruebas en la PC de la página CUMPLE: (1) la cuenta de edad/días contra un oráculo independiente en Python,
# (2) contraste WCAG por estilo, (3) capturas por estilo en docs/capturas/. Uso: tools/test-cumple.sh
set -euo pipefail
cd "$(cd "$(dirname "$0")/.." && pwd)"
PY="${PYTHON:-/tmp/rd/py/cpython-3.12.16-linux-x86_64-gnu/bin/python3}"
G=firmware/src/boards/touch349/gadget
OUT="$(mktemp -d)"; trap 'rm -rf "$OUT"' EXIT
"${CXX_HOST:-/tmp/rd/zigpkg/ziglang/zig}" c++ -std=c++17 -O1 -Wall -Itools/test/stubs -I"$G" -DBOARD_TOUCH349 \
  tools/test/cumple_host.cpp "$G/Cumple.cpp" "$G/Vfd.cpp" "$G/Theme.cpp" -o "$OUT/cumple_host"
"$OUT/cumple_host" tabla > "$OUT/tabla.txt"
"$PY" -I - "$OUT/tabla.txt" <<'PYEOF'
import sys, datetime as dt
NAC = dt.date(2006, 12, 10)
bad = 0
print(f"{'fecha':<12}{'válida':<8}{'edad':<6}{'días vividos':<14}{'días al próximo':<17}{'XP%':<5}{'cumple':<7}{'saludo'}")
for line in open(sys.argv[1]):
    y, m, d, valida, edad, vividos, faltan, xp, es, saludo = map(int, line.split())
    try:
        f = dt.date(y, m, d); ok_fecha = 2026 <= y <= 2099
    except ValueError:
        f = None; ok_fecha = False
    if not ok_fecha:
        esperado = (0,)  # sin hora confiable: nada de números
        res = 'OK' if valida == 0 else 'MAL'
    else:
        edad_e = f.year - 2006 - ((f.month, f.day) < (12, 10))
        ultimo = dt.date(f.year if (f.month, f.day) >= (12, 10) else f.year - 1, 12, 10)
        prox = dt.date(ultimo.year + 1, 12, 10)
        faltan_e = 0 if f == ultimo else (prox - f).days
        xp_e = 100 if f == ultimo else (f - ultimo).days * 100 // (prox - ultimo).days
        ok = (valida == 1, edad == edad_e, vividos == (f - NAC).days, faltan == faltan_e, xp == xp_e, es == (f == ultimo), saludo == (f.month == 12 and f.day >= 10))
        res = 'OK' if all(ok) else 'MAL'
    bad += res != 'OK'
    print(f"{y}-{m:02d}-{d:02d}  {'sí' if valida else 'NO (--)':<8}{edad if valida else '--':<6}{vividos if valida else '--':<14}{faltan if valida else '--':<17}{xp if valida else '--':<5}{'sí' if es else '':<7}{'sí' if saludo else ''}  {res}")
print('TABLA:', 'todo bien' if bad == 0 else f'{bad} filas MAL')
sys.exit(1 if bad else 0)
PYEOF
echo; echo "Contraste WCAG (peor caso de la tinta contra el fondo en su zona; pide >= 4.5):"
"$OUT/cumple_host" contraste | tee "$OUT/contraste.txt"
awk '{ for (i = 1; i <= NF; i++) if ($i ~ /^[0-9]+\.[0-9]+$/ && $i + 0 < 4.5) { print "FALLA: " $0; bad = 1 } } END { exit bad }' "$OUT/contraste.txt"
mkdir -p docs/capturas "$OUT/ppm"
"$OUT/cumple_host" render "$OUT/ppm"
for f in "$OUT"/ppm/*.ppm; do "$PY" -I tools/ppm2png.py "$f" "docs/capturas/$(basename "${f%.ppm}").png"; done
echo "capturas en docs/capturas/: $(ls docs/capturas | wc -l) archivos"
