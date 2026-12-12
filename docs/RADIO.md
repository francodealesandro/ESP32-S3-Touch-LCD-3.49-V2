# Radio: emisoras por defecto de esta versión

Fuente: [radio-browser.info](https://www.radio-browser.info/search?countrycode=AR&order=clickcount&reverse=true&hidebroken=true)
(API, consultada el 2026-12-12; todas con `lastcheckok=1`). Orden de los botones: **LOFI primero**, luego Argentina. Las URL están en
[`Stations.h`](../firmware/src/boards/touch349/gadget/Stations.h). Ninguna lleva claves ni tokens.

Probadas con `curl` el 2026-12-12 (~16:50 ART) imitando al reproductor (`Icy-MetaData: 1`, siguiendo redirecciones, ~8 s de audio).
El códec se confirma con los primeros bytes de la trama: `ff fb` = MP3 (MPEG-1 capa III), `ff f1` = AAC (ADTS).

| Botón | Emisora | URL guardada | Códec / bitrate | Resultado de la prueba |
|---|---|---|---|---|
| LOFI | LOFI 24/7 y las otras 5 de siempre | (sin cambios, ver `Stations.h`) | MP3 128 | las de phosphor, sin tocar |
| DISNEY | Radio Disney 94.3 | `http://playerservices.streamtheworld.com/api/livestream-redirect/DISNEY_ARG_BA.mp3` | MP3 128 kbps (`ff fb`) | 200, 1 redirección a `…live.streamtheworld.com:80`, ~258 KB en 8 s, `icy-metaint=16000`. Alternativa AAC (`DISNEY_ARG_BAAAC.aac`, `ff f1`, 128): también 200 |
| LA100 | La 100 · 99.9 FM | `http://playerservices.streamtheworld.com/api/livestream-redirect/FM999_56.mp3` | MP3 96 kbps (`ff fb`) | 200, 1 redirección a `:80`, ~192 KB, `icy-metaint=16000` |
| MITRE | Mitre AM 790 | `http://playerservices.streamtheworld.com/api/livestream-redirect/AM790_56AAC.aac` | AAC+ (HE-AAC) 64 kbps (`ff f1`; ADTS dice LC a 22,05 kHz = SBR implícito) | 200, 1 redirección a `:80`, ~299 KB, `audio/aacp`. El decodificador de la placa (libfaad dentro de ESP32-audioI2S) tiene SBR y PS activados |
| URBANA | Urbana Play 104.3 | `http://live-ar1.cdnrad.com/hls/radio-285/live.m3u8` | **HLS**: segmentos `.ts` de 2 s con **solo audio AAC** (ADTS), verificado leyendo el PMT del segmento | lista 200 y segmento 200 (13,7 KB) también por http. No existe un stream directo MP3/AAC en radio-browser (solo HLS). La otra URL HLS de la lista (`vmf.edge-apps.net`) es de una variante con `RESOLUTION`, la descarté |
| CRISTO | Radio Cristiana FM 88.3 | `http://rr5100.globalhost1.com/8540/stream` | MP3 128 kbps (`ff fb`) | 200, sin redirecciones, ~372 KB, `icy-metaint=32768` |

## Qué sabemos y qué no

- **Todas suenan desde acá (la torre)**: respuesta 200 con bytes de audio con el códec esperado. **No se probaron en la placa**: no hay
  placa conectada a esta instancia.
- **HLS (Urbana):** `ESP32-audioI2S 3.4.4` (la librería de la placa) trae soporte de listas `.m3u8` con segmentos TS/AAC y pide PSRAM (la placa tiene
  OPI PSRAM). Pero **no lo probamos en el equipo**: si Urbana no suena, es la primera sospechosa. Se baja un segmento cada ~2 s.
- **TLS:** la placa soporta HTTPS (la librería usa `setInsecure()`, o sea que **no valida el certificado**: cifra pero no autentica), y ya había
  emisoras https en la lista. Para las de streamtheworld usamos `http://` porque la redirección también termina en `:80` (como las emisoras turcas de
  phosphor), así no se gasta RAM en un handshake TLS mientras suena el audio. Las URL `https://` de las mismas emisoras también responden 200.
- **Cristiana:** elegimos *Radio Cristiana FM 88.3* (etiquetas en radio-browser: `bible, cristiana, evangelio, gospel, religious`) y no
  *Radio Cristiana Argentina* (Zeno, `https://stream.zeno.fm/f2m3wyrxcfhvv`; también 200, MP3 128, pasaba música de adoración) porque la de 88.3 es un
  stream directo, sin redirección y sin token que vence al minuto (los de Zeno llevan un `zt=` firmado de 60 s). Ojo: el encabezado `icy-name` de ese
  servidor dice «radio cristiana fm 92.5» (el servidor aloja más de una radio de la misma red); en la placa se muestra el nombre de nuestra lista, no el de
  ese encabezado. **No pudimos comprobar que no pase publicidad rara**: solo escuchamos (analizamos) ~8 s. Alternativa lista para cambiar desde la
  página de ajustes: la de Zeno.
- Las emisoras que las IAs no pueden escuchar: lo que suena de verdad lo confirma una persona.
- **Placas que ya guardaron los ajustes:** si la lista guardada es la original de phosphor **sin editar**, al arrancar esta versión se reemplaza
  por esta. Si la persona la editó, no se toca (se puede volver a armar desde `regalo-de-doni.local/settings`).
- Los otros géneros de phosphor (80s, Synthwave, 90s, Chillout, Jazz, turco) ya no vienen por defecto (los botones son 7 como máximo): se pueden
  volver a agregar desde la página de ajustes.
