// regalo-donato: página "CUMPLE", archivo nuevo. Usa el kit vfd:: así se ve en los 4 looks (VFD, C64, Amiga, 2600).
#if defined(BOARD_TOUCH349)

#include <Arduino.h>
#include "Cumple.h"
#include "Donato.h"
#include "Vfd.h"
#include "Theme.h"

namespace {

using namespace vfd;

int msg_idx = 0;
uint32_t msg_since = 0, confetti_until = 0;

// Días desde 1970-01-01 para una fecha civil (algoritmo de Howard Hinnant, sin librerías ni zona horaria).
long daysFromCivil(int y, int m, int d)
{
  y -= m <= 2;
  long era = (y >= 0 ? y : y - 399) / 400;
  long yoe = y - era * 400;
  long doy = (153L * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + doe - 719468;
}

// Dibujo en pixel art de la torta (cada '#' es un bloque de s x s).
const char *const FLAMA_A[] = { ".#.", "###", ".#." };
const char *const FLAMA_B[] = { "#..", "###", ".#." };
const char *const VELA[] = { "##", "##", "##", "##", "##" };
const char *const GLASEADO[] = { "#####################", "#.##..##.###.##..##.#" };
const char *const CUERPO[] = { "#####################", "#####################", "#####################",
                               "#####################", "#####################", "#####################" };
const char *const PLATO[] = { "#########################", "#########################" };

void torta(int x, int y, bool frame_b)
{
  const int s = 5;
  const char *const *flama = frame_b ? FLAMA_B : FLAMA_A;
  sprite(flama, 3, x + 18, y, s, HOT);
  sprite(flama, 3, x + 78, y, s, HOT);
  sprite(VELA, 5, x + 20, y + 15, s, LIT);
  sprite(VELA, 5, x + 80, y + 15, s, LIT);
  sprite(GLASEADO, 2, x, y + 40, s, HOT);
  sprite(CUERPO, 6, x, y + 50, s, LIT);
  rect(x, y + 65, 21 * s, 3, BG);  // franja entre pisos
  rect(x, y + 80, 21 * s, 3, BG);
  sprite(PLATO, 2, x - 10, y + 80, s, DIM);
}

// Parte el texto en renglones de a lo sumo `max` caracteres sin cortar palabras. Devuelve cuántos renglones (<= n).
int envolver(const char *s, int max, char lines[][48], int n)
{
  int count = 0;
  const char *p = s;
  while (*p && count < n) {
    while (*p == ' ') p++;
    const char *end = p, *last_space = nullptr;
    int glyphs = 0;
    while (*end && glyphs < max) {
      if (*end == ' ') last_space = end;
      // un carácter UTF-8 (1 a 4 bytes) cuenta como un solo glifo
      end++;
      while ((*end & 0xC0) == 0x80) end++;
      glyphs++;
    }
    if (*end && last_space && last_space > p) end = last_space;
    int len = end - p;
    if (len > 47) len = 47;
    memcpy(lines[count], p, len);
    lines[count][len] = 0;
    count++;
    p = end;
  }
  return count;
}

}  // namespace

void Cumple_Tap()
{
  msg_idx = (msg_idx + 1) % DONATO_MSG_COUNT;
  msg_since = millis();
}

void Cumple_Hold()
{
  confetti_until = millis() + 3000;
}

bool Cumple_Busy()
{
  return (int32_t)(confetti_until - millis()) > 0;
}

void Cumple_Draw(const DateTime &now)
{
  uint32_t t = millis();
  if (t - msg_since >= DONATO_MSG_MS) {
    msg_idx = (msg_idx + 1) % DONATO_MSG_COUNT;
    msg_since = t;
  }
  clear();

  const bool hora_ok = now.year >= 2024;
  bool es_cumple = false;
  int edad = 0, dias_vividos = 0, dias_faltan = 0, xp = 0;
  if (hora_ok) {
    es_cumple = now.month == DONATO_NAC_MES && now.day == DONATO_NAC_DIA;
    bool ya_cumplio = now.month > DONATO_NAC_MES || (now.month == DONATO_NAC_MES && now.day >= DONATO_NAC_DIA);
    edad = now.year - DONATO_NAC_ANIO - (ya_cumplio ? 0 : 1);
    long hoy = daysFromCivil(now.year, now.month, now.day);
    dias_vividos = hoy - daysFromCivil(DONATO_NAC_ANIO, DONATO_NAC_MES, DONATO_NAC_DIA);
    int anio_ult = ya_cumplio ? now.year : now.year - 1;
    long ultimo = daysFromCivil(anio_ult, DONATO_NAC_MES, DONATO_NAC_DIA);
    long proximo = daysFromCivil(anio_ult + 1, DONATO_NAC_MES, DONATO_NAC_DIA);
    dias_faltan = proximo - hoy;
    xp = (int)((hoy - ultimo) * 100L / (proximo - ultimo));
  }

  // Torta con velas a la izquierda; abajo la edad en dígitos de 7 segmentos.
  torta(34, 6, (t / 300) % 2);
  if (hora_ok) {
    char nivel[8];
    snprintf(nivel, sizeof(nivel), "%d", edad);
    seg(nivel, 40, 118, 26, 44, 5, 6, Ink{ LIT, HALO, GHOST });
  }

  const int X = 184;
  char buf[96];

  // Línea 1: saludo.
  const bool saludo = hora_ok && now.month == DONATO_NAC_MES && now.day >= DONATO_NAC_DIA;
  bool salto = Cumple_Busy();
  if (salto) snprintf(buf, sizeof(buf), "¡SALTO DE FE!");
  else if (saludo) snprintf(buf, sizeof(buf), "¡FELIZ CUMPLE, %s!", DONATO_NOMBRE);
  else if (hora_ok) snprintf(buf, sizeof(buf), "%s · NIVEL %d", DONATO_NOMBRE, edad);
  else snprintf(buf, sizeof(buf), "%s", DONATO_NOMBRE);
  text(buf, X, 10, 3, 2, Ink{ HOT, HOTH, GHOST });

  // Línea 2: nivel y días de partida (el día del cumple alterna con el logro).
  if (hora_ok) {
    if (es_cumple && (t / 4000) % 2) snprintf(buf, sizeof(buf), "LOGRO DESBLOQUEADO: NIVEL %d", edad);
    else snprintf(buf, sizeof(buf), "NIVEL %d · %d DÍAS DE PARTIDA", edad, dias_vividos);
    text(buf, X, 42, 2, 2, LIT_INK);
  }

  // Mensaje de la familia (hasta 3 renglones) con el nombre de quien lo manda.
  const DonatoMsg &m = DONATO_MENSAJES[msg_idx];
  snprintf(buf, sizeof(buf), "%s:", m.quien);
  text(buf, X, 68, 2, 2, Ink{ HOT, NONE, GHOST });
  char lines[3][48];
  int n = envolver(m.texto, 36, lines, 3);
  for (int i = 0; i < n; i++) text(lines[i], X, 86 + i * 17, 2, 2, DIM_INK);

  // Barra de XP hasta el próximo cumple.
  if (hora_ok) {
    snprintf(buf, sizeof(buf), "FALTAN %d DÍAS PARA EL NIVEL %d", dias_faltan, edad + 1);
    text(buf, X, 138, 2, 2, DIM_INK);
    const int bw = W - X - 12;
    frame(X, 158, bw, 8, GHOST);
    rect(X + 2, 160, (bw - 4) * xp / 100, 4, HOT);
  }

  // Confeti: partículas en posiciones calculadas con el tiempo (sin memoria).
  if (salto) {
    uint32_t dt = 3000 - (confetti_until - t);
    for (int i = 0; i < 70; i++) {
      uint32_t h = (uint32_t)(i + 1) * 2654435761u;
      int px = (h >> 8) % W;
      int py = (int)(((h >> 3) % 120) + dt * (30 + (h >> 20) % 60) / 1000) % H;
      uint16_t c = (i % 3 == 0) ? HOT : (i % 3 == 1) ? LIT : DIM;
      rect(px, py, 4, 4, c);
    }
  }
}

#endif
