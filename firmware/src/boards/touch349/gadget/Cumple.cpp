// regalo-donato: página "CUMPLE", archivo nuevo. Usa el kit vfd:: así se ve en los 4 estilos (VFD, C64, Amiga, 2600).
#include <Arduino.h>
#include "Cumple.h"
#include "CumpleCalc.h"
#include "Donato.h"
#include "Vfd.h"

namespace {

using namespace vfd;

uint32_t confetti_until = 0;

constexpr uint16_t C(int r, int g, int b) { return ((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3); }

// Degradado vertical por franjas de 4 px entre dos colores.
void degradado(int y0, int y1, int r0, int g0, int b0, int r1, int g1, int b1)
{
  for (int y = y0; y < y1; y += 4) {
    int n = y1 - y0 - 1 > 0 ? y1 - y0 - 1 : 1, k = y - y0;
    rect(0, y, W, y + 4 > y1 ? y1 - y : 4, C(r0 + (r1 - r0) * k / n, g0 + (g1 - g0) * k / n, b0 + (b1 - b0) * k / n));
  }
}

// Estrellitas fijas (posiciones por hash, sin memoria) solo a la derecha del panel de la torta.
void estrellas(uint16_t color, int cantidad)
{
  for (int i = 0; i < cantidad; i++) {
    uint32_t h = (uint32_t)(i + 7) * 2654435761u;
    rect(184 + (int)((h >> 9) % 440), 8 + (int)((h >> 3) % 156), 2, 2, color);
  }
}

// Pixel art de la torta (cada '#' es un bloque de s x s).
const char *const FLAMA_A[] = { ".#.", "###", ".#." };
const char *const FLAMA_B[] = { "#..", "###", ".#." };
const char *const VELA[] = { "##", "##", "##", "##", "##" };
const char *const GLASEADO[] = { "#####################", "#.##..##.###.##..##.#" };
const char *const CUERPO[] = { "#####################", "#####################", "#####################",
                               "#####################", "#####################", "#####################" };
const char *const PLATO[] = { "#########################", "#########################" };

void torta(int x, int y, bool frame_b, const CumpleTintas &t, uint16_t fondo)
{
  const int s = 5;
  const char *const *flama = frame_b ? FLAMA_B : FLAMA_A;
  sprite(flama, 3, x + 18, y, s, t.acento);
  sprite(flama, 3, x + 78, y, s, t.acento);
  sprite(VELA, 5, x + 20, y + 15, s, t.principal);
  sprite(VELA, 5, x + 80, y + 15, s, t.principal);
  sprite(GLASEADO, 2, x, y + 40, s, t.acento);
  sprite(CUERPO, 6, x, y + 50, s, t.principal);
  rect(x, y + 65, 21 * s, 3, fondo);  // franja entre pisos
  sprite(PLATO, 2, x - 10, y + 80, s, t.secundaria);
}

}  // namespace

// Colores de texto por estilo. Se eligen (no se heredan de la paleta) para que el texto pase WCAG 4.5:1 contra el fondo
// de cada estilo; tools/test-cumple.sh lo calcula y lo informa.
CumpleTintas Cumple_Tintas(int tema)
{
  switch (tema) {
    case 1: return { C(255, 255, 255), C(184, 199, 111), C(206, 206, 236), NONE, NONE };      // C64
    case 2: return { C(255, 255, 255), C(255, 136, 0), C(184, 214, 255), NONE, NONE };        // Amiga
    case 3: return { C(236, 236, 236), C(252, 188, 116), C(160, 160, 200), NONE, NONE };      // 2600
    default: return { 0x77BC, C(255, 105, 210), C(110, 190, 184), 0x0248, 0x6888 };                     // VFD
  }
}

// Fondo propio de cada estilo, todo con rectángulos (cero bytes de assets).
void Cumple_Fondo(int tema)
{
  noClip();
  switch (tema) {
    case 1: {  // C64: azul con rayas de barrido y una ventana más clara para la torta
      clear(C(53, 40, 121));
      for (int y = 6; y < H - 6; y += 4) rect(0, y, W, 1, C(46, 34, 108));
      rect(10, 10, 170, 152, C(64, 50, 138));
      frame(10, 10, 170, 152, C(108, 94, 181));
      break;
    }
    case 2: {  // Amiga: azul profundo, barras "copper" arriba y abajo, ventana tipo Workbench
      degradado(0, H, 0, 40, 96, 0, 58, 124);
      for (int i = 0; i < 6; i++) {
        rect(0, i, W, 1, C(255, 120 + i * 18, 0 + i * 10));
        rect(0, H - 1 - i, W, 1, C(255, 120 + i * 18, 0 + i * 10));
      }
      rect(10, 12, 168, 148, C(0, 32, 82));
      frame(10, 12, 168, 148, C(255, 255, 255));
      rect(10, 12, 168, 12, C(255, 136, 0));
      break;
    }
    case 3: {  // 2600: negro con bloques de "campo de juego" y franjas de atardecer en el panel de la torta
      clear(C(0, 0, 0));
      for (int x = 0; x < W; x += 16) {
        rect(x, 0, 8, 6, C(24, 26, 80));
        rect(x + 8, H - 6, 8, 6, C(24, 26, 80));
      }
      static const uint16_t SOL[] = { C(60, 24, 0), C(76, 36, 0), C(92, 48, 8), C(108, 60, 16) };
      for (int i = 0; i < 4; i++) rect(0, 106 + i * 10, 176, 10, SOL[i]);
      break;
    }
    default: {  // VFD: noche violeta, estrellas y piso de cuadrícula "synthwave"
      degradado(0, H, 0, 8, 12, 14, 0, 30);
      estrellas(C(24, 34, 60), 26);
      const uint16_t linea = C(90, 12, 120);
      for (int i = 0; i < 5; i++) rect(0, 116 + i * i * 2 + i * 4, 176, 1, linea);  // horizontales cada vez más separadas
      for (int k = -5; k <= 5; k++)
        for (int y = 108; y < H; y += 2) rect(86 + k * 30 * (y - 108) / 64, y, 1, 2, linea);  // verticales que convergen
      break;
    }
  }
}

void Cumple_Hold(uint32_t ms) { confetti_until = ms + 3000; }
bool Cumple_Busy(uint32_t ms) { return (int32_t)(confetti_until - ms) > 0; }

void Cumple_Draw(int anio, int mes, int dia, int tema, uint32_t ms)
{
  const CumpleTintas t = Cumple_Tintas(tema);
  const CumpleCuenta c = cumple_calcular(anio, mes, dia, DONATO_NAC_ANIO, DONATO_NAC_MES, DONATO_NAC_DIA);
  Cumple_Fondo(tema);

  // Torta con velas a la izquierda; abajo la edad en dígitos de 7 segmentos (solo con hora confiable).
  torta(34, 6, (ms / 300) % 2, t, tema == 1 ? C(64, 50, 138) : tema == 0 ? C(8, 4, 20) : tema == 2 ? C(0, 32, 82) : C(0, 0, 0));
  char buf[64];
  if (c.valida) {
    snprintf(buf, sizeof(buf), "%d", c.edad);
    seg(buf, 40, 114, 26, 40, 5, 6, Ink{ t.principal, t.halo_principal, NONE });
  } else {
    text("--", 44, 126, 4, 3, Ink{ t.principal, t.halo_principal, NONE });
  }

  const int X = 190;
  const bool confeti = Cumple_Busy(ms);

  // Línea 1: saludo.
  if (confeti) snprintf(buf, sizeof(buf), "¡SALTO DE FE!");
  else if (c.valida && c.saludo) snprintf(buf, sizeof(buf), "¡FELIZ CUMPLE, %s!", DONATO_NOMBRE);
  else snprintf(buf, sizeof(buf), "¡HOLA, %s!", DONATO_NOMBRE);
  text(buf, X, 12, 3, 2, Ink{ t.acento, t.halo_acento, NONE });

  // Línea 2: nivel (el día del cumple alterna con el logro).
  if (c.valida && c.es_cumple && (ms / 4000) % 2) snprintf(buf, sizeof(buf), "LOGRO DESBLOQUEADO!");
  else if (c.valida) snprintf(buf, sizeof(buf), "NIVEL %d", c.edad);
  else snprintf(buf, sizeof(buf), "NIVEL --");
  text(buf, X, 52, 4, 3, Ink{ t.principal, t.halo_principal, NONE });

  // Línea 3: días de partida.
  if (c.valida) snprintf(buf, sizeof(buf), "%ld DÍAS DE PARTIDA", c.dias_vividos);
  else snprintf(buf, sizeof(buf), "-- DÍAS DE PARTIDA");
  text(buf, X, 92, 3, 2, Ink{ t.secundaria });

  // Línea 4: barra de XP hasta el próximo cumple.
  if (c.valida && c.es_cumple) snprintf(buf, sizeof(buf), "¡HOY SUBISTE DE NIVEL!");
  else if (c.valida) snprintf(buf, sizeof(buf), "FALTAN %d DÍAS PARA EL NIVEL %d", c.dias_faltan, c.edad + 1);
  else snprintf(buf, sizeof(buf), "FALTAN -- DÍAS PARA EL NIVEL --");
  text(buf, X, 128, 2, 2, Ink{ t.secundaria });
  const int bw = W - X - 14;
  frame(X, 152, bw, 10, t.secundaria);
  if (c.valida) rect(X + 2, 154, (bw - 4) * c.xp / 100, 6, t.acento);

  // Confeti: partículas en posiciones calculadas con el tiempo (sin memoria).
  if (confeti) {
    uint32_t dt = 3000 - (confetti_until - ms);
    for (int i = 0; i < 70; i++) {
      uint32_t h = (uint32_t)(i + 1) * 2654435761u;
      int px = (h >> 8) % W;
      int py = (int)(((h >> 3) % 120) + dt * (30 + (h >> 20) % 60) / 1000) % H;
      rect(px, py, 4, 4, i % 3 == 0 ? t.acento : i % 3 == 1 ? t.principal : t.secundaria);
    }
  }
}
