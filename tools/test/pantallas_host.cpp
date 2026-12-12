// regalo-donato: simulación en la PC de las pantallas con texto nuevo que dibuja Touch349Ui.cpp con u8g2 (arranque y configuración de Wi-Fi).
// OJO: reproduce las MISMAS llamadas y fuentes que Touch349Ui.cpp (showNotice / showSetup), pero es una copia: si cambia allá, hay que
// cambiarlo acá. Monocromo (la placa lo muestra con su paleta). Uso: pantallas_host <dir> <version-id>
extern "C" {
#include "u8g2.h"
}
#include <stdio.h>
#include <string.h>
#include <string>

static const int W = 640, H = 172, MARGIN = 20;
static u8g2_t u8g2;
static uint8_t buf[640 * 22];

static uint8_t d_cb(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
  static u8x8_display_info_t info;
  info.tile_width = 80; info.tile_height = 22; info.pixel_width = 640; info.pixel_height = 172;
  switch (msg) {
    case U8X8_MSG_DISPLAY_SETUP_MEMORY: u8x8_d_helper_display_setup_memory(u8x8, &info); return 1;
    default: return 1;
  }
}
static uint8_t nop(u8x8_t *, uint8_t, uint8_t, void *) { return 1; }

static void centered(int y, const char *t) { int x = (W - u8g2_GetUTF8Width(&u8g2, t)) / 2; u8g2_DrawUTF8(&u8g2, x < 0 ? 0 : x, y, t); }

static void save(const char *dir, const char *name)
{
  char p[256]; snprintf(p, sizeof p, "%s/%s.ppm", dir, name);
  FILE *f = fopen(p, "wb"); fprintf(f, "P6\n%d %d\n255\n", W, H);
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { int on = (buf[(y / 8) * W + x] >> (y % 8)) & 1; int v = on ? 255 : 0; fputc(v, f); fputc(v, f); fputc(v, f); }
  fclose(f);
}

static void begin() { u8g2_ClearBuffer(&u8g2); u8g2_SetDrawColor(&u8g2, 1); }

int main(int argc, char **argv)
{
  const char *dir = argv[1], *id = argv[2];
  u8g2_SetupDisplay(&u8g2, d_cb, nop, nop, nop);
  u8g2_SetupBuffer(&u8g2, buf, 22, u8g2_ll_hvline_vertical_top_lsb, U8G2_R0);
  // arranque (firmware.ino: showNotice("REGALO DE DONI", FW_ID "  ·  Conectando al Wi-Fi...") -> Touch349Ui.cpp showNotice)
  begin();
  u8g2_SetFont(&u8g2, u8g2_font_helvB24_te); centered(84, "REGALO DE DONI");
  u8g2_SetFont(&u8g2, u8g2_font_helvR12_te);
  std::string linea = std::string(id) + "  \xC2\xB7  Conectando al Wi-Fi..."; centered(118, linea.c_str());
  save(dir, "arranque");
  // configuración de Wi-Fi (showSetup); el QR es un recuadro de referencia
  begin();
  u8g2_SetFont(&u8g2, u8g2_font_helvB18_te); u8g2_DrawUTF8(&u8g2, MARGIN, 30, "Configurar Wi-Fi");
  u8g2_DrawHLine(&u8g2, MARGIN, 40, W - 2 * MARGIN);
  u8g2_SetFont(&u8g2, u8g2_font_helvR10_te);
  int y = 64;
  u8g2_DrawUTF8(&u8g2, MARGIN, y, "1. Conectate a esta red con el celu, o escane\xC3\xA1 el QR:"); y += 20;
  u8g2_SetFont(&u8g2, u8g2_font_helvB12_te); u8g2_DrawUTF8(&u8g2, MARGIN + 14, y, "Regalo-de-Doni-1A2B"); y += 22;
  u8g2_SetFont(&u8g2, u8g2_font_helvR10_te);
  u8g2_DrawUTF8(&u8g2, MARGIN, y, "2. En la p\xC3\xA1gina que se abre: Configure WiFi, eleg\xC3\xAD tu red y pon\xC3\xA9 la clave"); y += 20;
  u8g2_DrawUTF8(&u8g2, MARGIN, y, "3. Nombre del equipo, ej. regalo-de-doni"); y += 20;
  u8g2_DrawUTF8(&u8g2, MARGIN, y, "4. Save");
  u8g2_SetFont(&u8g2, u8g2_font_6x13_te); u8g2_DrawUTF8(&u8g2, MARGIN, 162, "Si no se abre, entr\xC3\xA1 a 192.168.4.1 en el navegador");
  u8g2_DrawFrame(&u8g2, W - 116 - MARGIN, 48, 116, 116);  // (acá va el QR)
  save(dir, "wifi-setup");
  return 0;
}
