# Phosphor · versión Custom para Donato

> **Esta es una versión modificada de [phosphor](https://github.com/melihkoray/phosphor), de [Melih Koray](https://melihkoray.com)**
> (licencia **GPL-3.0**). Está **basada en phosphor v2.0.3**; el proyecto, las pantallas, los juegos, las imágenes y casi todo el
> código son obra de Melih. Este repositorio es un **regalo de cumpleaños para Donato**: lo traducimos al español rioplatense
> y le agregamos una pantalla de cumpleaños. Abajo, en [Qué cambiamos](#qué-cambiamos-respecto-de-phosphor-v203), está la lista
> completa. El README original, sin tocar, está en [`docs/README-phosphor-original.md`](docs/README-phosphor-original.md).
>
> 👉 **Proyecto original:** https://github.com/melihkoray/phosphor · [página del proyecto](https://melihkoray.com/projects/phosphor)

![Phosphor en la barra Waveshare de 3,49": la cabaña nevada, la chimenea, el transatlántico, la radio, el 21, una tormenta y la pecera](media/readme/board-3d.webp)

Phosphor convierte la **[Waveshare ESP32-S3-Touch-LCD-3.49](https://www.waveshare.com/esp32-s3-touch-lcd-3.49.htm)**, una
pantalla alargada de 640×172, en un aparatito retro de escritorio: reloj, clima, radio por internet, temporizadores,
escenas de píxeles para dejar andando, tres juegos y algunas herramientas chicas. Cada página se dibuja cuatro veces, como
un viejo display fluorescente de vacío (VFD), estilo C64, estilo Amiga y estilo 2600.

![El mismo reloj y las mismas escenas en los estilos VFD, C64, Amiga y 2600](media/readme/hero.gif)

**[Instalar desde el navegador →](https://esp.fdealesandro.com.ar/donato/)** (Chrome o Edge en una compu, cable USB, sin
instalar nada). Ahí hay dos botones: **Instalar Custom** (esta versión) e **Instalar phosphor original** (la de Melih, sin
cambios), para ir y volver cuando quieras.

> [!WARNING]
> Instalar reemplaza lo que tenga la placa ahora, incluida la demo de fábrica de Waveshare. No se hace respaldo y
> phosphor no la puede restaurar. En una primera instalación, tildá **Borrar dispositivo** en el instalador para empezar de cero.
> Si ya tenés phosphor o Custom instalado y solo querés cambiar de una versión a la otra, **dejá esa casilla sin tildar**:
> se conservan el Wi-Fi y los ajustes (las dos versiones usan la misma tabla de particiones).

> [!IMPORTANT]
> **Esta versión está armada para la placa V2** (pegatina **V2** en la caja, **Rev1.1** impreso en la placa). El
> firmware detecta la versión de la placa al arrancar. Según el proyecto original, la V1 debería andar (sus pines y el reset del panel
> coinciden con la demo V1 de Waveshare), pero nadie lo confirmó todavía. Nosotros tampoco la probamos.

## Qué cambiamos respecto de phosphor v2.0.3

Todos los archivos que tocamos llevan un comentario `// regalo-donato:` en la primera línea (GPL §5a). Todo lo que no está en esta
lista es phosphor tal cual.

- **Español rioplatense en lugar de turco** como segundo idioma (por defecto; el inglés sigue estando). Voseo («Tocá», «Deslizá»,
  «Mantené»), días y meses en español, y tildes y Ñ en las fuentes retro (VFD, C64, Amiga, 2600).
- **Página nueva CUMPLE**, la que se ve al arrancar y la segunda del anillo (después del reloj): torta con velas que titilan,
  `¡FELIZ CUMPLE, DONATO!` del 10 al 31 de diciembre, el **nivel** (la edad), los **días de partida** (días desde el nacimiento) y una barra
  de «XP» hasta el próximo cumple, con un fondo propio en cada estilo. **Mantener apretado** tira confeti y dice `¡SALTO DE FE!`.
  La edad sale de la fecha del equipo (hora de Argentina, UTC−3) y sube sola cada 10 de diciembre. **Sin hora válida** (sin Wi-Fi y con el
  reloj interno en 2000 o 1970) no muestra números falsos: muestra `--`. El nombre y la fecha están en
  [`Donato.h`](firmware/src/boards/touch349/gadget/Donato.h) y la cuenta en
  [`CumpleCalc.h`](firmware/src/boards/touch349/gadget/CumpleCalc.h).

  | VFD | C64 | Amiga | 2600 |
  |---|---|---|---|
  | ![CUMPLE en VFD](docs/capturas/VFD-tras-el-cumple.png) | ![CUMPLE en C64](docs/capturas/C64-tras-el-cumple.png) | ![CUMPLE en Amiga](docs/capturas/Amiga-tras-el-cumple.png) | ![CUMPLE en 2600](docs/capturas/2600-tras-el-cumple.png) |

  *Son simulaciones hechas en una PC con el código real de la página (`tools/test-cumple.sh`), no fotos de la placa.*
- **Valores por defecto para Argentina:** ciudad Buenos Aires (solo para el clima y la zona horaria), UTC−3, nombre del equipo `regalo-de-doni`
  (`regalo-de-doni.local`) y red de configuración `Regalo-de-Doni-XXXX`.
- **Radio:** los botones por defecto son **LOFI** (las de siempre) y luego las de Argentina: **Radio Disney 94.3, La 100, Mitre AM 790, Urbana Play 104.3 y Radio Cristiana FM 88.3**
  (de [radio-browser.info](https://www.radio-browser.info), probadas el 12/12/2026; detalle y límites en [`docs/RADIO.md`](docs/RADIO.md)). Los otros géneros de phosphor se
  pueden volver a agregar desde la página de ajustes.
- **Nombre: REGALO DE DONI** en la pantalla de arranque («REGALO DE DONI · Conectando al Wi-Fi...»), en el portal de configuración Wi-Fi
  (título y red `Regalo-de-Doni-XXXX`), en el nombre de red del equipo (`regalo-de-doni.local`) y en las páginas web del equipo.
- **Versión visible:** la versión y el id de compilación (el commit corto) se ven al arrancar, en **Ajustes > Acerca de**, en la pantalla Info y en
  `GET /status` (`fw` y `build`), y son los mismos que figuran en el manifiesto y en la página de instalación; ver [Versión instalable](#versión-instalable).
- **Ajustes → Acerca de**, en dos pantallas: la página de actualización (`esp.fdealesandro.com.ar/donato`) con la versión instalada, y este
  repositorio con el crédito a phosphor.
- **Volver visible:** todas las pantallas de Ajustes muestran `< DESLIZA: VOLVER` (el gesto de deslizar hacia un costado ya existía).
  La página web de ajustes tiene un enlace **← Volver**.
- **Aviso de versión nueva:** una vez por día el equipo consulta `https://esp.fdealesandro.com.ar/donato/base/manifest.json` (en lugar del
  sitio de phosphor) y, si hay una versión más nueva, lo avisa en Acerca de. Nunca instala nada solo.
- **Página de instalación** propia, en español, con esp-web-tools alojado en el mismo sitio (sin cargar nada de otros servidores).
- La página web de ajustes (`regalo-de-doni.local/settings`) está en español.

## Zona de juego: tocá la mesa para jugar al 21

![21 contra un crupier de dibujitos, estilo Amiga](media/readme/21.gif)

Blackjack contra un crupier de dibujitos, diez manos por partida. No hace falta tocar la pantalla: el sensor de movimiento de la
placa siente tus nudillos sobre la mesa. Un golpe para plantarte, dos para pedir carta (o tocá CARTA y BASTA).

## Guardián del Faro

![Guardián del Faro](media/readme/keeper.gif)

Un juego propio de Melih en el estilo de las maquinitas LCD de los años 80. Los barcos van hacia las rocas por tres carriles; tocá un carril para
encenderlo y desviar el barco. Segmentos fijos con sus fantasmas apagados, Juego A y un Juego B más rápido y con más barcos; con tres
fallas se acaba la noche.

## Radio por internet

![La página de radio en estilo VFD](media/readme/radio-vfd.gif)
![La página de radio, estilo Amiga, con un patrón de tracker que corre con la música](media/readme/radio-amiga.gif)

Hasta siete botones de género; tocá uno de nuevo para pasar a la siguiente emisora. Los bailarines y el ecualizador se mueven con la música
(mantenelos apretados para ver otro aspecto).
Buscá emisoras en la página de ajustes con [Radio Browser](https://www.radio-browser.info) o pegá tu propia emisora (MP3 y AAC). La alarma
te despierta con la radio.

## Una página, cuatro máquinas

![La cabaña nevada, la chimenea y el clima en los estilos VFD, C64, Amiga y 2600](media/readme/machines.png)

Las escenas se vuelven a dibujar con la resolución y los colores de cada máquina, no solo se recolorean: 16 colores en la C64, 32 de 4096
en la Amiga, 4 por línea en la 2600. Cambiá el estilo en **Ajustes > Tema** en la placa.

## Y muchas más

![Pecera, faro, transatlántico, temporizador de enfoque, reloj y alarma, menú de juegos, cabaña nevada, reloj de arena, carrera, herramientas, moneda y ajustes](media/readme/more.png)

Y la placa de verdad sobre el escritorio de Melih (inclinarla inclina el mar bajo el transatlántico):

![Phosphor en la mano: inclinar la placa inclina el mar bajo el transatlántico](media/hero.gif)

## Qué hace

Las otras páginas, en estilo VFD:

| | |
|---|---|
| ![Reloj](media/clock.gif) | **Reloj.** Dígitos grandes de segmentos, fecha, batería, 12 o 24 horas. Alarma: tocá la campana para activarla o apagarla, tocá las horas (+1) o los minutos (+5) de la alarma para ponerla; te despierta con la radio. |
| ![Clima](media/weather.gif) | **Clima.** Ahora y los próximos tres días para tu ciudad ([Open-Meteo](https://open-meteo.com), sin clave). Tocá para ver los días siguientes. |
| ![Temporizador](media/timer.gif) | **Temporizador.** Sumá o restá 1, 5 o 10 minutos con el dedo, hasta 99; suena al terminar. |
| ![Enfoque](media/study.gif) | **Temporizador de enfoque.** Rondas pomodoro en un cuartito de estudio. |

Escenas de píxeles, para dejar andando:

- **Pecera:** tocá para dar de comer, mantené apretado para la noche. Una vez por día, un visitante raro.
- **Cabaña nevada:** tocá o sacudí para revolver la nieve, mantené apretado para un globo de nieve; luces de fiesta en invierno.
- **Hogar:** un gato duerme junto al fuego. Tocá para despertarlo, inclinás la placa para un ovillo de lana, mantené apretado para agregar un leño.
- **Faro:** sigue la hora del día. Tocá para una ola grande, mantené apretado para una tormenta.
- **Barco:** un transatlántico que se inclina con la placa. Mantené apretado para la sirena; de vez en cuando, una ballena.
- **Lámpara de lava** (tocá para nuevos colores) y un **reloj de arena** que se da vuelta inclinando la placa.

### Juegos

![Carrera, estilo Amiga](media/screens/runner-amiga.png)

Guardián del Faro y 21 (arriba), y **Carrera**: tocá la parte de arriba de la pantalla para saltar y la de abajo para agacharte. Arqueros,
bichos, pozos y repisas; el paisaje cambia cada 400 m. Los récords se guardan en la placa.

### Herramientas

![El menú de Herramientas, estilo 2600](media/screens/tools-2600.png)

Nivel de burbuja (tocar fija el cero), moneda (tocá o sacudí), respiración en caja (4-4-4-4), marcador (tocá +1, mantené −1) y una lámpara de
pantalla (tocá para cambiar de color, deslizá arriba o abajo para el brillo). En cualquier app o juego, deslizá hacia un costado para volver a su menú
(en un juego, desde la pantalla de pausa o de título).

### Ajustes en la placa

![La página de Ajustes, estilo Amiga](media/screens/settings-amiga.png)

La última página. Estilo, formato del reloj, unidad de temperatura, idioma (español o inglés), brillo, ciudad, cambio automático de página,
luces de fiesta, atenuación nocturna, qué páginas se muestran, páginas de ayuda con cada gesto, Wi-Fi (con un código QR que abre la página de
ajustes en el celu) y Acerca de (en esta versión: la página de actualización, la versión instalada y el repositorio con los créditos). En todas
las pantallas de Ajustes, `< DESLIZA: VOLVER`.

## Puesta en marcha

Necesitás la [Waveshare ESP32-S3-Touch-LCD-3.49](https://www.waveshare.com/esp32-s3-touch-lcd-3.49.htm) (esta versión está armada para la
V2) y un cable USB-C que pase datos.

1. Abrí la [página de instalación](https://esp.fdealesandro.com.ar/donato/), conectá la placa con un cable USB-C de datos, apretá
   **Instalar Custom** y elegí **USB JTAG/serial debug unit** en la lista de puertos (`cu.usbmodem…` en Mac, `COMx` en Windows,
   `ttyACM0` en Linux). ¿No sabés cuál es? Desenchufá la placa y volvé a enchufarla: la que reaparece es la placa.
2. La placa se reinicia y muestra una red Wi-Fi con nombre tipo `Regalo-de-Doni-1A2B` y un código QR. Conectate desde el celu (sin
   contraseña); se abre una página de configuración. Si no se abre, o el navegador muestra sitios normales, apagá los datos móviles y escribí
   `http://192.168.4.1` en el navegador (si ves un menú, tocá **Configure WiFi**). Elegí tu Wi-Fi de casa (2,4 GHz), escribí la clave,
   bajá hasta **Device name** (viene como `regalo-de-doni`; si querés, ponele otro nombre corto: es el que vas a escribir en el paso siguiente) y
   tocá **Save**. Anotate el nombre. (¿Lo perdiste? **Ajustes > Wi-Fi** en la placa muestra su dirección IP y un QR de la página de ajustes.)
   Esa página de configuración viene de la librería WiFiManager y está en inglés.
3. Con el celu de nuevo en tu Wi-Fi de casa (datos móviles otra vez prendidos), abrí `http://<nombre del equipo>.local/settings` con el
   nombre del paso 2, por ejemplo `http://regalo-de-doni.local/settings`. Si el celu no abre direcciones `.local` (algunos Android), usá la
   dirección IP de la placa que figura en **Ajustes > Wi-Fi**. Ahí configurás:
   - **Ciudad:** buscala por nombre; el clima y la zona horaria la siguen.
   - **Idioma:** textos en pantalla en español o en inglés.
   - **Reloj:** 12 o 24 horas.
   - **Temporizador de enfoque:** minutos de enfoque, descanso corto y descanso largo.
   - **Radio:** grupos y emisoras. Buscá en [Radio Browser](https://www.radio-browser.info) o pegá la URL de una emisora, probala en el
     equipo, reordená, borrá, exportá la lista a un archivo y volvé a importarla.

Los ajustes se guardan en la placa y sobreviven a los reinicios y a las actualizaciones (una reinstalación con **Borrar dispositivo** los borra).

**Táctil:** deslizá a la izquierda para la página siguiente, a la derecha para la anterior, arriba o abajo para el volumen; los toques manejan los
botones de cada página. Mantené apretado sobre el reloj para prender o apagar la alarma, y sobre un temporizador para reiniciarlo.
**Ajustes > Ayuda** en la placa lista todos los gestos. **Botones de la placa:** PWR prende y apaga la pantalla (mantenelo 3 s para apagar);
BOOT cambia el brillo. Si lo mantenés entre 3 y 5 s y lo soltás, apaga la placa; si lo mantenés 5 s, olvida el Wi-Fi y abre la configuración.
BOOT mantenido mientras reinicia sigue abriendo el modo de descarga USB. RESET reinicia.

<img src="docs/img/buttons.jpg" width="600" alt="El borde trasero de la placa: los botones BOOT, PWR y RESET a la izquierda, el parlante en el medio">

## Si algo no anda

- **No aparece «USB JTAG/serial debug unit» en la lista de puertos:** probá con otro cable (muchos solo cargan) o con otro puerto USB. Si sigue
  sin aparecer: mantené apretado BOOT mientras enchufás el cable.
- **La placa no se conecta a tu Wi-Fi:** lo más común es una clave mal escrita (los celus ponen la primera letra en mayúscula); mantené BOOT 5
  segundos y probá de nuevo. El ESP32 además solo funciona en 2,4 GHz: elegí la red que no sea 5G si hay dos.
- **Desapareció el Wi-Fi o la página de configuración:** mantené BOOT 5 segundos. La placa olvida el Wi-Fi guardado y vuelve a abrir la
  configuración hasta que la termines. (Después de un reinicio con un Wi-Fi guardado que falla, se abre sola, pero solo por 3 minutos.)
- **La página de configuración no se abre, o el navegador muestra sitios normales:** el celu está con datos móviles. Apagalos, seguí conectado
  a `Regalo-de-Doni-…` («sin internet» es normal) y escribí `http://192.168.4.1` en el navegador.
- **Te olvidaste el nombre del equipo:** **Ajustes > Wi-Fi** en la placa muestra la dirección IP y un QR de la página de ajustes. La lista de
  dispositivos conectados de tu router también la tiene.
- **`regalo-de-doni.local` no abre:** tenés que estar en el mismo Wi-Fi que la placa. Algunos Android no pueden abrir `.local`: usá una compu o la
  dirección IP de la placa.
- **Una emisora no suena:** usá Probar en la página de ajustes. Se prueban emisoras MP3 y AAC.

## Compilarlo vos mismo

Hace falta [arduino-cli](https://arduino.github.io/arduino-cli/) y el core de ESP32, más Python 3 para empaquetar los assets:

```bash
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install "U8g2@2.36.18" "WiFiManager@2.0.17" "SensorLib@0.3.1"   # el resto está en libraries/
```

```bash
tools/build-donato.sh v1.0.4          # compila Custom; las partes para flashear quedan en build/out/ (con SHA256SUMS.txt)
tools/build-site-donato.sh v1.0.4 <carpeta-con-el-release-de-phosphor-v2.0.3>   # arma el sitio estático web/donato/
tools/test-bootguard.sh             # simula arranques fallidos, recuperación y modo seguro en la PC
tools/test-cumple.sh                  # pruebas en la PC: cuenta de edad y días, contraste de texto por estilo y capturas
```

`build.sh` es el script original de phosphor. La actualización por Wi-Fi de phosphor queda **apagada** en esta versión: sin
`firmware/secrets.h` (no hay uno en el repo, y no lo creamos) no se compila ninguna clave. Si querés usarla, copiá
`firmware/secrets.h.example` a `firmware/secrets.h` y ponele un `OTA_TOKEN` largo y aleatorio, como explica el README original.

El sitio de instalación (`web/donato/`) usa [esp-web-tools](https://esphome.github.io/esp-web-tools/) 10.5.2, que se baja y se verifica contra el
hash de `web/VENDOR.lock` al armar el sitio. La instalación se hace **por partes** (nunca con una imagen fusionada) para no borrar la memoria
donde viven las redes Wi-Fi guardadas. En `web/donato/ORIGEN.md` están el commit y los sha256 de cada archivo.

## API HTTP

Los endpoints principales, HTTP común en tu red local (`GET /status` también te dice la IP de la placa):

| Pedido | |
|---|---|
| `GET /status` | estado en JSON (IP, página, batería, ...) |
| `GET /screen` | la pantalla actual, RGB565 crudo de 640×172 |
| `POST /page` `name=clock\|cumple\|radio\|weather\|timer\|study\|hourglass\|aquarium\|snow\|fire\|sea\|wave\|lava\|tools\|play\|settings` | mostrar una página |
| `POST /cmd` `name=radio arg=next\|stop\|toggle\|<índice>` | control de la radio (también `vol`, `alarm`, `timer`) |
| `POST /cmd` `name=theme arg=vfd\|c64\|amiga\|atari` | cambiar el estilo |
| `POST /cmd` `name=app arg=fener\|blackjack\|runner\|level\|coin\|breathe\|score\|lamp\|close` | abrir o cerrar una app o un juego |
| `POST /text` `text=... title=... ttl=60` | mostrar un mensaje |
| `GET/POST /api/settings` | los ajustes como líneas `clave=valor` (el POST necesita el encabezado `X-Phosphor: 1`) |
| `POST /update` | actualización del firmware; necesita el encabezado `X-Token` (ver arriba) |

## Notas de seguridad

Lo que sigue es lo que dice el proyecto original y lo que cambiamos nosotros. **No hicimos una auditoría de seguridad propia** del
firmware ni de la página de instalación.

- Está pensado para una red hogareña. Cualquiera que esté en el mismo Wi-Fi puede cambiar páginas, radio, brillo y mensajes, sin contraseña. Solo
  escribir los ajustes pide un encabezado propio (`X-Phosphor`), para que otros sitios abiertos en tu navegador no puedan cambiarlos.
  No expongas el equipo a internet.
- Las actualizaciones de firmware, el cambio de nombre y el reinicio del Wi-Fi por red piden `OTA_TOKEN`. Los binarios publicados de esta versión
  no tienen ninguno, así que eso queda apagado.
- Lo que sale del equipo, según el código: el clima ([Open-Meteo](https://open-meteo.com)), servidores NTP (la hora), las emisoras que elijas
  y, **una vez por día, una consulta a `esp.fdealesandro.com.ar/donato`** para leer el número de la última versión (en phosphor original esa
  consulta iba al sitio de Melih; la cambiamos). La página de ajustes, en el navegador del celu, también habla con la geocodificación de Open-Meteo y con Radio Browser.
- Los binarios de esta versión los compilamos nosotros (no GitHub Actions) y no tienen firma de procedencia propia. Para el release
  **original** v2.0.3 que ofrece nuestra página de instalación, comprobamos el `SHA256SUMS.txt` del release y la verificación de procedencia de
  GitHub (`gh attestation verify`) antes de copiarlo (ver [`web/donato/ORIGEN.md`](web/donato/ORIGEN.md)).

## Versión instalable

<!-- VERSION-INICIO -->
**Versión preparada: `v1.0.4 (a8200b3)`**. Es exactamente la cadena que muestra la placa (al arrancar, en **Ajustes > Acerca de**, en la
pantalla Info y en `GET /status`: `fw` + `build`) y la que figura en el manifiesto y en la página de instalación.

| Versión (id en la placa) | Commit del código | sha256 de `phosphor.bin` |
|---|---|---|
| **v1.0.4 (a8200b3)** | `a8200b3` | `733d1917a330c7948662a61ef25c670d3af96a38484510a433ee2d6cc37c1e57` |

Esta versión sondea BOOT y PWR también mientras el portal Wi-Fi está abierto, antes de que empiece `loop()`. PWR mantenido 3 s apaga; BOOT
mantenido entre 3 y 5 s y soltado apaga, mientras que mantener BOOT 5 s conserva el borrado del Wi-Fi. Pasan las pruebas host de BootGuard y
cumple, y el checksum de todos los archivos del sitio valida. El firmware no se probó en la placa.

Si lo que ves en la placa no coincide, no es esta versión: reinstalá desde la página. La tabla completa (con el original y las versiones retiradas)
está en [`web/donato/ORIGEN.md`](web/donato/ORIGEN.md).
<!-- VERSION-FIN -->




## Créditos y licencia

**phosphor es de [Melih Koray](https://melihkoray.com)** ([repositorio original](https://github.com/melihkoray/phosphor)). Esta versión está
basada en **phosphor v2.0.3** y se publica bajo la misma licencia, **GPL-3.0**: ver [LICENSE](LICENSE). Si recibís el programa compilado, tenés
derecho a pedir el código fuente; está en este repositorio.

Usa [ESP32-audioI2S](https://github.com/schreibfaul1/ESP32-audioI2S) (GPL-3.0, incluida en `libraries/`),
[QRCode](https://github.com/ricmoo/qrcode) (MIT, incluida en `libraries/`), [U8g2](https://github.com/olikraus/u8g2) (BSD-2-Clause),
[WiFiManager](https://github.com/tzapu/WiFiManager) (MIT), [SensorLib](https://github.com/lewisxhe/SensorLib) (MIT), los drivers de pantalla y
touch AXS15231B de Espressif (Apache-2.0) y [ESP Web Tools](https://esphome.github.io/esp-web-tools/) para el instalador.

Según el proyecto original, las imágenes de fondo de las escenas en los estilos C64, Amiga y 2600 se generaron con un modelo de imágenes de IA
(los prompts están en [`design/retro-proto/gen/`](design/retro-proto/gen)) y después se recortaron a la resolución, la paleta y los límites de
color de cada máquina con [`convert.py`](design/retro-proto/convert.py). Las fuentes de 8×8 están dibujadas para este proyecto; no se copió
ninguna fuente de ROM. Commodore 64, Amiga y Atari 2600 son marcas de sus dueños; los estilos solo imitan su aspecto. Sin relación con Waveshare.

Todas las imágenes y animaciones de este README (`media/`, `docs/img/`) son del proyecto original de Melih Koray; las capturas de la página
CUMPLE (`docs/capturas/`) son simulaciones nuestras.

Hecho por [Melih Koray](https://melihkoray.com) · [Página del proyecto](https://melihkoray.com/projects/phosphor) · [Proyecto original en GitHub](https://github.com/melihkoray/phosphor)  
Versión Custom, regalo de cumpleaños para Donato: traducción y pantalla de cumpleaños de Franco y su equipo de IAs.
