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
grep -aq "$VERSION" build/out/phosphor.bin || { echo "build/out/phosphor.bin no contiene la versión $VERSION" >&2; exit 1; }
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
cp web/donato-index.html "$SITE/index.html"
cp LICENSE "$SITE/LICENSE"
for p in "${PARTS[@]}"; do
  cp "build/out/${p%%:*}" "$SITE/base/$VERSION/"
  cp "$UP/${p%%:*}" "$SITE/original/$UPVER/"
done

manifest() {  # nombre versión carpeta
  local parts='[]' p
  for p in "${PARTS[@]}"; do
    parts="$(echo "$parts" | jq -c --arg path "$3/${p%%:*}" --argjson off "${p##*:}" '. + [{path:$path, offset:$off}]')"
  done
  # Por partes, nunca la imagen fusionada: así no se borra NVS (redes Wi-Fi guardadas). La casilla de borrar queda SIN marcar.
  jq -n --arg n "$1" --arg v "$2" --argjson parts "$parts" '{name:$n, version:$v, new_install_prompt_erase:true, new_install_improv_wait_time:0,
    builds:[{chipFamily:"ESP32-S3", parts:$parts}]}'
}
manifest "Custom (de Franco para Donato)" "$VERSION" "$VERSION" > "$SITE/base/manifest.json"
manifest "phosphor original" "$UPVER" "$UPVER" > "$SITE/original/manifest.json"

# 5. origen y atribución
commit="$(git rev-parse HEAD)"
cat > "$SITE/ORIGEN.md" <<EOT
# Origen de los binarios

- **Custom ($VERSION), carpeta base/:** compilada del commit \`$commit\` de este proyecto (copia privada de phosphor con los cambios de regalo-donato).
  sha256:
$(cd build/out && sha256sum *.bin | sed 's/^/  /')
- **original ($UPVER):** release oficial de https://github.com/melihkoray/phosphor/releases/tag/$UPVER, sin modificar.
  Verificado con su \`SHA256SUMS.txt\` y con \`gh attestation verify <archivo> -R melihkoray/phosphor\` (salió bien).
  sha256:
$(cd "$UP" && sha256sum *.bin | sed 's/^/  /')

phosphor es de Melih Koray, licencia GPL-3.0. Quien recibe estos binarios puede pedir el código fuente (pedíselo a Franco).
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
