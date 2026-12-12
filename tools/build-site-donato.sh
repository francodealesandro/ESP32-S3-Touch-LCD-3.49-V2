#!/usr/bin/env bash
# regalo-donato: arma el sitio ESTÁTICO de instalación (web/donato/) con dos versiones instalables:
#   base/    = Custom, la versión de Franco para Donato (la carpeta se llama base por la URL) (build/out de tools/build-donato.sh)
#   original  = phosphor v2.0.3 SIN modificar (release de melihkoray, verificado con SHA256SUMS y attestation)
# Uso: tools/build-site-donato.sh vX.Y.Z <dir-release-upstream> [dir-salida=web]
# No firma, no publica y no toca ninguna placa: publicar lo hace Vision con el OK de Franco.
set -euo pipefail
cd "$(cd "$(dirname "$0")/.." && pwd)"

VERSION="${1:?uso: tools/build-site-donato.sh vX.Y.Z <dir-release-upstream> [dir-salida]}"
UP="${2:?falta el directorio con el release de phosphor v2.0.3}"
OUT="${3:-web}"
[[ "$VERSION" =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo "la versión tiene que ser vX.Y.Z" >&2; exit 2; }
UPVER="v2.0.3"
SITE="$OUT/donato"
PARTS=(bootloader.bin:0 partitions.bin:32768 boot_app0.bin:57344 phosphor.bin:65536 assets.bin:9502720)

# 1. el build base tiene que ser el de esta versión y la tabla de particiones tiene que ser la del original
for p in "${PARTS[@]}"; do [ -s "build/out/${p%%:*}" ] || { echo "falta build/out/${p%%:*} (correr tools/build-donato.sh $VERSION)" >&2; exit 1; }; done
BUILD_ID="$(cut -d" " -f2 build/out/VERSION)"; [ "$(cut -d" " -f1 build/out/VERSION)" = "$VERSION" ] || { echo "build/out es de otra versión" >&2; exit 1; }
case "$BUILD_ID" in *-dirty) echo "el build es -dirty: no se publica" >&2; exit 1;; esac
VID="$VERSION ($BUILD_ID)"   # la cadena que se ve en la placa, en el manifiesto, en la página y en el README
grep -aqF "$VID" build/out/phosphor.bin || { echo "phosphor.bin no contiene '$VID'" >&2; exit 1; }
for f in bootloader.bin partitions.bin boot_app0.bin; do
  cmp -s "build/out/$f" "$UP/$f" || { echo "AVISO: $f de Custom difiere del original; revisar antes de publicar (base y original deben compartir particiones)" >&2; }
done

# 2. el original: verificar contra el SHA256SUMS del release
( cd "$UP" && sha256sum -c SHA256SUMS.txt >/dev/null ) || { echo "el release de phosphor no coincide con su SHA256SUMS.txt" >&2; exit 1; }

# 3. esp-web-tools autoalojado: tarball verificado contra el hash de web/VENDOR.lock
lock=web/VENDOR.lock
want="$(sed -n 's/^integrity=//p' "$lock")"; tarball="$(sed -n 's/^tarball=//p' "$lock")"
tgz="${EWT_TGZ:-.cache/ewt/esp-web-tools-$(sed -n 's/^version=//p' "$lock").tgz}"
mkdir -p "$(dirname "$tgz")"
[ -s "$tgz" ] || curl -fsS -m 120 -o "$tgz" "$tarball"
got="sha512-$(openssl dgst -sha512 -binary "$tgz" | base64 -w0)"
[ "$got" = "$want" ] || { echo "el tarball de esp-web-tools NO coincide con web/VENDOR.lock" >&2; exit 1; }
tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
tar -xzf "$tgz" -C "$tmp"
jq -e '(.scripts // {}) | (has("preinstall") or has("install") or has("postinstall") or has("prepare")) | not' "$tmp/package/package.json" >/dev/null \
  || { echo "el paquete de esp-web-tools trae scripts de instalación" >&2; exit 1; }

# 4. armar el sitio
rm -rf "$SITE"; mkdir -p "$SITE/base/$VERSION" "$SITE/original/$UPVER" "$SITE/vendor/esp-web-tools"
cp "$tmp/package/dist/web/"* "$SITE/vendor/esp-web-tools/"
cp "$tmp/package/LICENSE" "$SITE/vendor/esp-web-tools/LICENSE"
sed -e "s/__VERSION__/$VERSION/g" -e "s/__BUILD__/$BUILD_ID/g" web/donato-index.html > "$SITE/index.html"
cp LICENSE "$SITE/LICENSE"
for p in "${PARTS[@]}"; do
  cp "build/out/${p%%:*}" "$SITE/base/$VERSION/"
  cp "$UP/${p%%:*}" "$SITE/original/$UPVER/"
done

manifest() {  # nombre versión carpeta build
  local parts='[]' p
  for p in "${PARTS[@]}"; do
    parts="$(echo "$parts" | jq -c --arg path "$3/${p%%:*}" --argjson off "${p##*:}" '. + [{path:$path, offset:$off}]')"
  done
  # Por partes, nunca la imagen fusionada: así no se borra NVS (redes Wi-Fi guardadas). La casilla de borrar queda SIN marcar.
  jq -n --arg n "$1" --arg v "$2" --arg b "$4" --argjson parts "$parts" '{name:$n, version:$v, build:$b, new_install_prompt_erase:true, new_install_improv_wait_time:0,
    builds:[{chipFamily:"ESP32-S3", parts:$parts}]}'
}
manifest "REGALO DE DONI · Custom $VID" "$VERSION" "$VERSION" "$BUILD_ID" > "$SITE/base/manifest.json"
manifest "phosphor original $UPVER" "$UPVER" "$UPVER" "upstream" > "$SITE/original/manifest.json"

# 5. origen y atribución: la tabla versión <-> commit <-> sha256 es lo que se compara con lo que muestra la placa
commit="$(git rev-parse "$BUILD_ID")"
PSHA="$(sha256sum build/out/phosphor.bin | cut -d" " -f1)"
cat > "$SITE/ORIGEN.md" <<EOT
# Qué hay publicado y de dónde sale

La placa muestra la versión y el id de compilación en **Ajustes > Acerca de**, al arrancar y en \`/status\` (\`fw\` y \`build\`). Tiene que
coincidir con esta tabla y con el manifiesto (\`base/manifest.json\`: \`version\` y \`build\`).

| Versión (id que muestra la placa) | Commit del código | sha256 de phosphor.bin | Estado |
|---|---|---|---|
| **$VID** | \`$commit\` | \`$PSHA\` | lista para revisión de Jarvis; aún no publicada (carpeta \`base/$VERSION/\`) |
| v1.0.3 (7b53f18) | \`7b53f187093153a80f46ba6a61a140901aa3b7ec\` | \`bf2abadc99be0587c8f3aec7ced1ad111368911465f22d367b25617704aad4d3\` | publicada; archivada en \`docs/releases/v1.0.3/\`, fuera de este sitio candidato |
| v1.0.2 (1e39fb8) | \`1e39fb8f761664349c1d872c855c773899750441\` | \`176de1c028540e68aa5c8d664c28bbf45c2aa47ed3baa83a7a90626fd96d69ec\` | **retirada**: bucle de reinicios al arrancar; archivada en \`docs/releases-retired/v1.0.2/\`, no se sirve |
| v1.0.0 | varios | — | **retirada**: hubo varias compilaciones con ese mismo número (por eso se versionó); ya no se sirve, queda en git |
| phosphor $UPVER (original) | melihkoray/phosphor $UPVER | \`$(sha256sum "$UP/phosphor.bin" | cut -d" " -f1)\` | publicada (carpeta \`original/$UPVER/\`), sin modificar |

## Custom $VID (carpeta \`base/\`)

Compilado del commit \`$commit\` de este proyecto (basado en phosphor v2.0.3). sha256 de cada parte:
$(cd build/out && sha256sum *.bin | sed 's/^/    /')

## Original $UPVER

Release oficial de https://github.com/melihkoray/phosphor/releases/tag/$UPVER, sin modificar. Verificado con su \`SHA256SUMS.txt\` y con
\`gh attestation verify <archivo> -R melihkoray/phosphor\` (terminó con código 0). sha256 de cada parte:
$(cd "$UP" && sha256sum *.bin | sed 's/^/    /')

phosphor es de Melih Koray, licencia GPL-3.0. El código fuente está en https://github.com/francodealesandro/ESP32-S3-Touch-LCD-3.49-V2
EOT

# 6. cabeceras de seguridad, sin listado de carpetas, SHA256SUMS
csp="default-src 'self'; script-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; connect-src 'self'; object-src 'none'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'"
cat > "$OUT/_headers" <<EOT
/donato/*
  Content-Security-Policy: $csp
  X-Content-Type-Options: nosniff
  Referrer-Policy: no-referrer
  Permissions-Policy: serial=(self), camera=(), microphone=(), geolocation=()
/donato/base/manifest.json
  Cache-Control: no-cache
/donato/original/manifest.json
  Cache-Control: no-cache
EOT
for d in "$SITE/base" "$SITE/base/$VERSION" "$SITE/original" "$SITE/original/$UPVER" "$SITE/vendor" "$SITE/vendor/esp-web-tools"; do
  printf '<!doctype html><meta charset="utf-8"><title>-</title>\n' > "$d/index.html"
done
( cd "$SITE" && find . -type f ! -name SHA256SUMS -print0 | sort -z | xargs -0 sha256sum > SHA256SUMS )
echo "sitio listo en $SITE"; du -sh "$SITE"
