# 🎂 Regalo para Donato

Una versión personalizada de [**phosphor**](https://github.com/melihkoray/phosphor), de **Melih Koray**, para la placa
**Waveshare ESP32-S3-Touch-LCD-3.49 V2** (pantalla táctil de 640×172). La armó Franco como regalo de cumpleaños para
Donato Bruno (20 años, 10/12/2006).

> **Atribución y licencia.** phosphor es software libre bajo **GPL-3.0** (ver [`LICENSE`](LICENSE)); el README original
> está en [`docs/README-phosphor-original.md`](docs/README-phosphor-original.md). Esta es una obra derivada y
> también es GPL-3.0. Quien recibe el binario puede pedir el código fuente. En el equipo, **Ajustes → Acerca de**
> muestra la atribución.

## Qué cambió respecto de phosphor v2.0.3

Todos los archivos tocados llevan un comentario `// regalo-donato:` en la primera línea (GPL §5a).

- **Español rioplatense** en vez de turco (voseo: «Tocá», «Deslizá», «Mantené»), por defecto; el inglés sigue disponible
  en Ajustes → Idioma. Días y meses en español. Las fuentes retro (VFD, C64, Amiga, 2600) dibujan las tildes con un
  puntito arriba y la Ñ con una rayita.
- **Página nueva CUMPLE** (la que aparece al arrancar, segunda en el anillo después del reloj): torta con velas que
  titilan, `¡FELIZ CUMPLE, DONATO!` entre el 10 y el 31/12, nivel (edad) y **días de partida**, barra de «XP» hasta el
  próximo cumple, y **mensajes de la familia** que rotan cada 8 s (un toque pasa al siguiente). **Mantener apretado** tira
  confeti y dice `¡SALTO DE FE!`. El 10/12 alterna con `LOGRO DESBLOQUEADO: NIVEL 20`. Sin hora válida (sin Wi-Fi y
  sin RTC) se oculta lo que depende de la fecha.
  Los textos y la fecha están en un solo archivo: [`firmware/src/boards/touch349/gadget/Donato.h`](firmware/src/boards/touch349/gadget/Donato.h).
- **Valores por defecto para Argentina:** ciudad Buenos Aires (solo para clima y zona horaria), UTC−3, nombre del equipo
  `donato` (`donato.local`), red de configuración `Donato-Setup-XXXX`.
- **Acerca de** con la atribución, y el aviso diario de versión nueva consulta
  `https://esp.fdealesandro.com.ar/donato/base/manifest.json` (un GET por día; no se manda nada más).
- La página web de ajustes (`donato.local/settings`) está en español.
- Lo demás (reloj, clima, radio, temporizador, escenas, herramientas, juegos) es phosphor tal cual.

No hay claves ni datos personales en el binario. La actualización por Wi-Fi (OTA) de phosphor queda **desactivada**
(no se compila ningún token). Una OTA firmada propia es trabajo futuro.

## Instalar y volver atrás (para Donato)

Abrí **https://esp.fdealesandro.com.ar/donato/** en Chrome o Edge de una compu, con la placa conectada por USB-C (cable
de datos):

- **Instalar Custom**: la versión de Franco para Donato (la de este proyecto). Sirve también para volver a Custom después de cambiar cosas.
- **Volver a phosphor original**: el release oficial v2.0.3 sin modificar.

La instalación es **por partes** y por defecto **no borra** la memoria: se conservan las redes Wi-Fi y los ajustes
(Custom y original comparten la misma tabla de particiones). La casilla «Borrar dispositivo» del instalador sí borra todo.

## Compilar (para quien quiera tocar el código)

phosphor es un proyecto de Arduino (no ESP-IDF puro). Hace falta `arduino-cli` con el core `esp32:esp32@3.3.12` y las
librerías `U8g2@2.36.18`, `WiFiManager@2.0.17`, `SensorLib@0.3.1` (el resto va en `libraries/`), y Python 3.

```bash
tools/build-donato.sh v1.0.0        # compila y deja las partes de flash en build/out/ (con SHA256SUMS.txt)
tools/build-site-donato.sh v1.0.0 <carpeta-con-el-release-de-phosphor-v2.0.3>   # arma web/donato/ (sitio estático)
```

`web/donato/` es el sitio estático: `base/` (Custom, esta versión; la carpeta conserva el nombre `base` en la URL), `original/` (release oficial verificado con su
`SHA256SUMS.txt` y `gh attestation verify`), `vendor/esp-web-tools/` (autoalojado, hash en `web/VENDOR.lock`),
`_headers` (CSP estricta) y [`ORIGEN.md`](web/donato/ORIGEN.md) con el commit y los sha256.

## Estado y trabajo futuro

Ver [`ESTADO.md`](ESTADO.md). Pendiente (fase 2): OTA firmada por Wi-Fi, radios argentinas verificadas, portal de Wi-Fi
traducido, y probar todo en la placa (el primer flasheo lo hace Franco, con respaldo previo de la flash).
