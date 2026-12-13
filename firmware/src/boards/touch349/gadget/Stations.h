// regalo-donato: lista de emisoras por defecto de esta versión (la de phosphor, con los géneros 80s/synth/90s/chill/jazz/turco, está en
// docs/README-phosphor-original.md y en el historial de git). Orden de los botones de la página de radio: LOFI primero, luego Argentina.
#pragma once
// Internet radio stations, by genre. Genre order is the order of the preset buttons on the radio page; pressing a genre again
// steps through its stations.

// These are only the defaults: the list people actually hear lives in the settings file (Settings.h) and is edited
// from the settings page (también se pueden volver a agregar los géneros de phosphor desde ahí).
//
// Fuente de las emisoras argentinas: radio-browser.info (https://www.radio-browser.info/search?countrycode=AR&order=clickcount&reverse=true&hidebroken=true),
// consultadas por API el 2026-12-12, todas con lastcheckok=1; probadas con curl el 2026-12-12 (HTTP 200, audio de verdad, códec por la
// cabecera de trama). Las de streamtheworld se guardan con http:// (la redirección también termina en http:80: no hace falta TLS, como
// las emisoras turcas de phosphor). Sin claves ni tokens en ninguna URL. Detalle de la prueba: docs/RADIO.md.

struct DefaultStation {
  uint8_t genre;
  const char *name;
  const char *url;
};

struct DefaultGroup {
  const char *key;   // en el botón (hasta 6 letras; acá hasta 6)
  const char *name;  // arriba del nombre de la emisora (hasta 16)
};

static const DefaultGroup DEFAULT_GROUPS[] = { { "LOFI", "Lo-fi" },    { "DISNEY", "Radio Disney" }, { "LA100", "La 100" },
                                               { "MITRE", "Mitre AM 790" }, { "URBANA", "Urbana Play" }, { "CRISTO", "Cristiana" } };
static constexpr int DEFAULT_GROUP_COUNT = sizeof(DEFAULT_GROUPS) / sizeof(DEFAULT_GROUPS[0]);
static constexpr int DEFAULT_STATION = 0;  // LOFI 24/7

static const DefaultStation DEFAULT_STATIONS[] = {
  { 0, "LOFI 24/7", "http://usa9.fastcast4u.com/proxy/jamz?mp=/1" },  // mp3 128 kbps
  { 0, "FLUX CHILLHOP", "https://streams.fluxfm.de/Chillhop/mp3-128/streams.fluxfm.de/" },  // mp3 128 kbps
  { 0, "SOMA FLUID", "http://ice1.somafm.com/fluid-128-mp3" },  // mp3 128 kbps
  { 0, "LOFI HIPHOP", "http://stream.zeno.fm/f3wvbbqmdg8uv" },  // mp3 128 kbps
  { 0, "CHILLHOP TUNES", "http://stream.zeno.fm/fyn8eh3h5f8uv" },  // mp3 128 kbps
  { 0, "FLUX LOFI", "http://streams.fluxfm.de/lofi/mp3-128/streams.fluxfm.de/" },  // mp3 128 kbps
  // Radio Disney Argentina 94.3 FM (radio-browser: AAC+ 128; el mp3 es la variante principal). Redirige a un servidor :80.
  { 1, "DISNEY 94.3", "http://playerservices.streamtheworld.com/api/livestream-redirect/DISNEY_ARG_BA.mp3" },  // mp3 128 kbps
  // La 100, 99.9 FM, Grupo Clarín. Es la más escuchada de Argentina en radio-browser (174 clics).
  { 2, "LA 100 99.9", "http://playerservices.streamtheworld.com/api/livestream-redirect/FM999_56.mp3" },  // mp3 96 kbps
  // Radio Mitre AM 790 (noticias). AAC+ (HE-AAC): ESP32-audioI2S trae el decodificador SBR/PS activado.
  { 3, "MITRE AM 790", "http://playerservices.streamtheworld.com/api/livestream-redirect/AM790_56AAC.aac" },  // aac+ 64 kbps
  // Urbana Play 104.3: solo existe como HLS (audio AAC en segmentos .ts de 2 s, sin video), sin tokens. Necesita PSRAM (la placa la tiene).
  { 4, "URBANA PLAY", "http://live-ar1.cdnrad.com/hls/radio-285/live.m3u8" },  // hls aac
  // Radio Cristiana FM 88.3 (evangelio, gospel; radio-browser: bible,cristiana,evangelio,gospel). Directa, sin redirecciones.
  { 5, "CRISTIANA 88.3", "http://rr5100.globalhost1.com/8540/stream" },  // mp3 128 kbps
};
static constexpr int DEFAULT_STATION_COUNT = sizeof(DEFAULT_STATIONS) / sizeof(DEFAULT_STATIONS[0]);
