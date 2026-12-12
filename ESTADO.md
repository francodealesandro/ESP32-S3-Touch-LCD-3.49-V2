# ESTADO: regalo-donato (leer esto primero si se perdió el contexto)

Actualizado: 2026-12-12 15:40 ART, por legion·regalo-donato (Sonnet, implementación; el diseño de abajo sigue vigente).
Festejo: **hoy 12/12, 19:00 ART**. Prioridad: una versión base instalable desde el navegador antes de las 18:00.

## Autorizaciones y límites (al 12/12)
- Franco aprobó vía Vision implementar, compilar y dejar todo listo para publicar (aprobación tipo `aprobacion`, hilo `h1212174819-29427`).
- **Publicar lo hace Vision**, no esta instancia: dejamos los artefactos en `web/` del repo y se los pasamos.
- **Nunca flashear una placa**: lo hace Franco desde la página.
- Firma de releases OTA: Vision, con OK de Jarvis sobre commit + sha256.
- Nada a `main` sin OK de Franco. Rama de trabajo: `feat/donato-base`.

## Hechos técnicos ya verificados
- phosphor es **Arduino** (no ESP-IDF puro): arduino-cli + core `esp32:esp32@3.3.12` (IDF 5.5 por debajo).
  `idf-torre` NO sirve: monta solo `/desarrollo/esp32-s3-lcd-349`. Friday aprobó compilar en el contenedor propio.
- Toolchain en `/tmp/rd` (se pierde si se recrea el contenedor; reinstalar así):
  - `/tmp/rd/tools/arduino-cli` v1.3.1, config `/tmp/rd/arduino-cli.yaml` (datos en `/tmp/rd/arduino15`, libs en `/tmp/rd/arduino-user`).
  - `arduino-cli --config-file /tmp/rd/arduino-cli.yaml core install esp32:esp32@3.3.12` y
    `lib install "U8g2@2.36.18" "WiFiManager@2.0.17" "SensorLib@0.3.1"`.
  - Python: `/tmp/rd/py/cpython-3.12.16-linux-x86_64-gnu/bin/python3` (vía uv), para `tools/pack_assets.py`.
  - Compilar: ver el comando en `tools/build-donato.sh` (sin wrappers raros: los comandos compuestos los frena el permiso).
- Base: tag `v2.0.3` de melihkoray/phosphor (== main para el firmware). Historial upstream conservado en la rama.
- Release upstream v2.0.3 (GitHub, 2026-11-24): `bootloader.bin`, `partitions.bin`, `boot_app0.bin`, `phosphor.bin`,
  `assets.bin`, `SHA256SUMS.txt`, con attestation de GitHub Actions (`gh attestation verify ... -R melihkoray/phosphor`).
- Tabla de particiones: `firmware/partitions.csv`. **No se toca**: así base y original comparten NVS (Wi-Fi) y `ffat` (ajustes)
  y se puede ir y volver entre ambas sin perder nada.
- OTA de phosphor por LAN (`POST /update` con `X-Token`) queda **desactivada** si no hay `firmware/secrets.h` (no hay).
  Bien así: un token dentro de un binario público se puede extraer.
- Idioma: `settings::tr()` + `L(en, tr)` (146 llamadas a `L("`, 20 a `settings::tr()`). Fuentes: u8g2 `helv*_te`
  (tienen Latin-1: á é í ó ú ñ ¿ ¡) y fuentes de 8x8/5x7 propias (VFD, C64, Amiga, 2600) que solo traen acentos turcos.

## Diseño (decidido por Opus)

### 1. Español rioplatense en vez de turco
- Se reemplaza el turco por español: `settings::tr()` pasa a `settings::es()`, `L(en, es)`, `lang=es|en`, **default `es`**.
  Ajustes en la placa: `ESPAÑOL` / `ENGLISH`. Todos los textos `tr` se reescriben en español rioplatense (voseo:
  "Tocá", "Deslizá", "Mantené"). Días: DOM LUN MAR MIÉ JUE VIE SÁB; meses: ENE FEB ... DIC y largos "Diciembre".
- Fuentes propias: en `Vfd.cpp` (mapa de acentos) agregar Á É Í Ó Ú (base + punto arriba) y Ñ (base + raya arriba);
  `¡`→`!` y `¿`→`?` si no hay glifo. Mismo criterio en las fuentes de tema (ThemeFonts / su mapeo). Si cuesta, sacar
  tildes en mayúsculas en las fuentes retro: se lee igual.
- Página web de ajustes (`SettingsPage.cpp`) y portal Wi-Fi: traducir lo visible si da el tiempo (fase 2 si no).

### 2. Página nueva "CUMPLE" (primera del anillo y la que aparece al arrancar)
`Mode::Cumple`, clave `"cumple"`, primer lugar en `PAGES[]`, `can_hide = true`. `state.mode` inicial = Cumple.
Pantalla 640x172, usando el kit `vfd::` (así sale en los 4 looks: VFD, C64, Amiga, 2600):

```
+--------------------------------------------------------------------------------------------+
|  [torta pixel]   ¡FELIZ CUMPLE, DONATO!                                (texto grande, HOT)  |
|  [velas "20"]    NIVEL 20 · 7.307 DÍAS DE PARTIDA                       (LIT, mediano)       |
|  [llamas que]    ROSELLA: ¡Feliz cumple, hermano! Que el nivel 20 venga con todos los logros. |
|  [titilan   ]    ── XP ████████████░░░░░░  FALTAN 363 DÍAS PARA EL NIVEL 21 ──   (DIM)       |
+--------------------------------------------------------------------------------------------+
```
- Izquierda (~170 px): torta en pixel art con `vfd::sprite`, velas con llamas que alternan 2 cuadros (cada 300 ms).
- Línea 1: del 10/12 al 31/12 dice `¡FELIZ CUMPLE, DONATO!`; el resto del año `DONATO · NIVEL 20`.
  El 10/12 (todo el día) además banner `LOGRO DESBLOQUEADO: NIVEL <edad>`.
- Línea 2: `NIVEL <edad> · <días vivido> DÍAS DE PARTIDA` (edad y días desde 10/12/2006, con la hora local ART).
- Línea 3: mensaje de la familia que rota cada 8 s (tap = siguiente). Si no entra, scroll horizontal o 2 líneas chicas.
- Línea 4: barra de "XP" = días desde el último cumple / días del año, y `FALTAN N DÍAS PARA EL NIVEL <edad+1>`.
- Mantener apretado: lluvia de confeti en pixeles 3 s y texto `¡SALTO DE FE!` (guiño a Assassin's Creed, sin logos ni arte).
- Sin hora válida (sin Wi-Fi y RTC vacío): ocultar líneas 2 y 4, dejar saludo y mensajes.
- Todo el texto y los mensajes en `firmware/src/boards/touch349/gadget/Donato.h` (un solo archivo para editar).

### 3. Mensajes de la familia (BORRADOR: Franco tiene que aprobarlos o cambiarlos)
Los escribió la IA; van firmados solo con el nombre. Nada de datos personales más allá de los nombres del brief.
1. ROSELLA: ¡Feliz cumple, hermano! Que el nivel 20 venga con todos los logros.
2. MAMÁ: ¡Feliz cumple, Donato! Te queremos mucho.
3. PAPÁ: ¡Feliz cumple! A seguir sumando XP.
4. KEVIN: ¡Feliz cumple, primo! Partida nueva, nivel 20.
5. FRANCO: Este aparatito es tuyo: cambialo, rompelo, y si algo sale mal, volvé a la base.
6. JULIETA: ¡Feliz cumple, Dona! Que sea un año épico.
7. MELINA: ¡Feliz cumple! Que tengas un gran año.
8. DANIEL: ¡Feliz cumple! 100% de sincronización este año.
9. NATY: ¡Feliz cumple, primo! Te quiero mucho.
10. LA FAMILIA: 20 años. Nada es verdad, todo está permitido... menos olvidarse de festejar.

### 4. Ajustes por defecto para Argentina
Idioma español, ciudad Buenos Aires (solo para clima y zona horaria; no es la dirección de nadie), zona
`America/Argentina/Buenos_Aires` (UTC−3, sin horario de verano), reloj 24 h, °C, nombre del equipo `donato`,
red de configuración `Donato-Setup-XXXX`. Las radios por defecto se dejan como vienen (fase 2: radios argentinas verificadas).

### 5. "Acerca de" y atribución (GPL-3.0)
- Ajustes > Acerca de: `REGALO PARA DONATO · VERSIÓN BASE <ver>` / `BASADO EN PHOSPHOR DE MELIH KORAY` /
  `LICENCIA GPL-3.0 · CÓDIGO: PEDÍSELO A FRANCO`.
- README en español: qué es, atribución, qué cambió, cómo instalar y volver a la base. LICENSE intacto.
- Cada archivo tocado lleva un comentario `// regalo-donato: <cambio>` en la cabecera (marca de cambios GPL §5a).

### 6. Actualizaciones
- Aviso diario de phosphor (`core/UpdateCheck.cpp`): pasa a leer `https://esp.fdealesandro.com.ar/donato/base/manifest.json`
  y muestra `esp.fdealesandro.com.ar/donato`. Versión del firmware: `v1.0.0` (formato vX.Y.Z que el aviso entiende).
  Sale del equipo una vez por día: un GET a nuestro sitio (IP del equipo visible para el hosting). Nada más.
- Actualizar = reinstalar desde la página por USB (botón "Instalar la base"), sin borrar: conserva Wi-Fi y ajustes.
- **Fase 2 (después del festejo): OTA firmada por Wi-Fi**, portando `main/ota_verify.c` de esp32-s3-lcd-349 (mbedtls,
  ECDSA P-256, manifiesto firmado, anti-downgrade, rollback). Necesita decisión de claves (Vision) y OK de Jarvis.

### 7. Sitio (`web/`, lo publica Vision en `esp.fdealesandro.com.ar/donato/`)
```
web/donato/index.html                 en español: "Instalar la versión de Franco (base)" y "Volver a phosphor original"
web/donato/base/manifest.json         partes: bootloader 0x0, partitions 0x8000, boot_app0 0xe000, app 0x10000, assets 0x910000
web/donato/base/v1.0.0/*.bin
web/donato/original/manifest.json     mismas direcciones, binarios del release upstream v2.0.3 (sin modificar)
web/donato/original/v2.0.3/*.bin
web/donato/SHA256SUMS, ORIGEN.md (commit, URLs del release upstream, sha256, resultado de gh attestation), LICENSE
web/donato/vendor/esp-web-tools/      10.5.2 autoalojado, hash de web/VENDOR.lock (copiado de esp32-s3-lcd-349)
web/_headers                          CSP estricta como docs/SITIO.md de esp32-s3-lcd-349
```
- Instalación **por partes** (nunca imagen fusionada: borraría NVS). `new_install_prompt_erase: true` (casilla sin marcar).
- La base y la original usan la misma tabla de particiones: se puede ir y volver cuando quiera.

## Plan de implementación (en orden; cada paso = commit chico)
1. `tools/build-donato.sh` + compilar phosphor sin cambios (valida el toolchain). ← en curso
2. Español: `settings::es()`, textos, días/meses, mapa de acentos.
3. Página CUMPLE + `Donato.h` con los mensajes.
4. Defaults Argentina, nombre `donato`, aviso de versión apuntando a nuestro sitio, "Acerca de".
5. Compilar limpio, `assets.bin`, sha256.
6. `web/` con los dos manifiestos, original verificado con attestation, página en español.
7. README en español. Push de `feat/donato-base`, PR (sin merge). Pasar a Jarvis commit + sha256; a Vision la carpeta `web/`.
8. Reporte a Friday. Fase 2 (OTA firmada, radios argentinas, portal traducido) queda anotada.

## Lo hecho
- [x] Rama `feat/donato-base` desde phosphor v2.0.3 con el brief integrado; toolchain en /tmp.
- [x] Español (`settings::es()`, `L(en, es)`), tildes en fuentes retro, defaults Argentina, nombre `donato`.
- [x] Página CUMPLE (`Cumple.cpp`, textos en `Donato.h`); queda 2.ª en el anillo (después del reloj, no 1.ª: los ajustes asumen que el índice 0 es el reloj) y es la que se ve al arrancar.
- [x] Acerca de + atribución; aviso de versión apunta a esp.fdealesandro.com.ar/donato; página web de ajustes en español.
- [x] Compila limpio (v1.0.0, 46 % de la app). `tools/build-site-donato.sh` arma `web/donato/` (base + original verificado, esp-web-tools 10.5.2 autoalojado). README en español.

## Pendiente / sin probar
- **Nada se probó en la placa ni en un navegador real.** No hay simulación visual de la página CUMPLE: el layout está calculado a mano (ver `Cumple.cpp`); puede necesitar ajustes de posición al verla.
- Primer flasheo: solo Franco, con respaldo `read_flash` previo.
- Fase 2: OTA firmada por Wi-Fi, radios argentinas verificadas, portal de Wi-Fi traducido, mensajes de la familia (borrador de la IA: Franco los aprueba o cambia en `Donato.h`).
