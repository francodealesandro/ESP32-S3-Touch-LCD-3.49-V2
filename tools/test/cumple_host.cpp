// regalo-donato: pruebas en la PC de la página CUMPLE. Compila el código REAL (Cumple.cpp, Vfd.cpp, Theme.cpp, fuente)
// contra stubs de Arduino. Modos:
//   cumple_host tabla                 tabla de la cuenta de edad/días (la compara tools/test-cumple.sh contra Python)
//   cumple_host contraste             ratio WCAG de cada tinta contra el peor pixel de fondo, por estilo
//   cumple_host render <dir>          vuelca capturas .ppm por estilo y estado
#include <Arduino.h>
#include "../../firmware/src/boards/touch349/gadget/Theme.h"
#include "../../firmware/src/boards/touch349/gadget/Cumple.h"
#include "../../firmware/src/boards/touch349/gadget/CumpleCalc.h"

static uint16_t canvas[vfd::W * vfd::H];
static const char *NOMBRE[] = { "VFD", "C64", "Amiga", "2600" };

static double lin(int v) { double c = v / 255.0; return c <= 0.03928 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4); }
static void rgb(uint16_t c, int &r, int &g, int &b) { r = (c >> 11) * 255 / 31; g = ((c >> 5) & 63) * 255 / 63; b = (c & 31) * 255 / 31; }
static double lum(uint16_t c) { int r, g, b; rgb(c, r, g, b); return 0.2126 * lin(r) + 0.7152 * lin(g) + 0.0722 * lin(b); }
static double ratio(double a, double b) { double hi = max(a, b), lo = min(a, b); return (hi + 0.05) / (lo + 0.05); }

// peor ratio de la tinta contra todos los pixeles del rectángulo
static double peor(uint16_t ink, int x0, int y0, int x1, int y1)
{
  double w = 1e9, li = lum(ink);
  for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) w = min(w, ratio(li, lum(canvas[y * vfd::W + x])));
  return w;
}

int main(int argc, char **argv)
{
  std::string modo = argc > 1 ? argv[1] : "";
  if (modo == "tabla") {
    // año mes dia -> valida edad dias_vividos dias_faltan xp es_cumple saludo
    int anios[] = { 2026, 2027, 2028, 2030 };
    for (int a : anios) for (int d = 9; d <= 11; d++) {
      CumpleCuenta c = cumple_calcular(a, 12, d, 2006, 12, 10);
      printf("%d %d %d %d %d %ld %d %d %d %d\n", a, 12, d, c.valida, c.edad, c.dias_vividos, c.dias_faltan, c.xp, c.es_cumple, c.saludo);
    }
    int extra[][3] = { { 2026, 12, 31 }, { 2027, 1, 1 }, { 2027, 12, 31 }, { 2028, 1, 1 }, { 2028, 2, 29 }, { 2028, 3, 1 }, { 2029, 12, 9 }, { 2029, 12, 10 },
                       { 2026, 1, 1 }, { 2000, 1, 1 }, { 1970, 1, 1 }, { 2025, 12, 31 }, { 2026, 2, 29 }, { 2026, 13, 1 }, { 2100, 1, 1 } };
    for (auto &e : extra) {
      CumpleCuenta c = cumple_calcular(e[0], e[1], e[2], 2006, 12, 10);
      printf("%d %d %d %d %d %ld %d %d %d %d\n", e[0], e[1], e[2], c.valida, c.edad, c.dias_vividos, c.dias_faltan, c.xp, c.es_cumple, c.saludo);
    }
    return 0;
  }
  vfd::begin(canvas);
  if (modo == "contraste") {
    for (int t = 0; t < 4; t++) {
      theme::set((theme::Id)t);
      vfd::clear(); Cumple_Fondo(t);
      CumpleTintas k = Cumple_Tintas(t);
      printf("%-6s principal %5.2f  acento %5.2f  secundaria %5.2f   (texto derecho) | cifras de la edad (principal): %5.2f\n", NOMBRE[t],
             peor(k.principal, 186, 8, 632, 166), peor(k.acento, 186, 8, 632, 166), peor(k.secundaria, 186, 8, 632, 166), peor(k.principal, 30, 112, 124, 158));
    }
    return 0;
  }
  if (modo == "render" && argc > 2) {
    struct E { const char *tag; int y, m, d; uint32_t ms; bool hold; } estados[] = {
      { "dia-normal", 2027, 3, 15, 1000, false }, { "cumple-2026", 2026, 12, 10, 1000, false }, { "tras-el-cumple", 2026, 12, 12, 1000, false },
      { "sin-hora", 2000, 1, 1, 1000, false }, { "confeti", 2026, 12, 10, 1000, true } };
    for (int t = 0; t < 4; t++) {
      theme::set((theme::Id)t);
      for (auto &e : estados) {
        Cumple_Hold(e.hold ? e.ms - 1500 : (uint32_t)-10000);  // sin hold: confeti vencido
        Cumple_Draw(e.y, e.m, e.d, t, e.ms);
        theme::decorate();
        char p[256]; snprintf(p, sizeof p, "%s/%s-%s.ppm", argv[2], NOMBRE[t], e.tag);
        FILE *f = fopen(p, "wb"); fprintf(f, "P6\n%d %d\n255\n", vfd::W, vfd::H);
        for (int i = 0; i < vfd::W * vfd::H; i++) { int r, g, b; rgb(canvas[i], r, g, b); fputc(r, f); fputc(g, f); fputc(b, f); }
        fclose(f);
      }
    }
    return 0;
  }
  if (modo == "acerca" && argc > 3) {  // cumple_host acerca <dir> "<id>": Acerca de (2 pantallas) y Ayuda, copia del layout de SettingsUi.cpp (drawLines)
    const char *id = argv[3];
    for (int t : { 0, 2 }) {
      theme::set((theme::Id)t);
      for (int pg = 0; pg < 2; pg++) {
        vfd::clear();
        std::string v = std::string("INSTALADA: ") + id;
        const char *p0[4] = { "esp.fdealesandro.com.ar/donato", v.c_str(), "REINSTALA DESDE ESA PAGINA", "SE CONSERVAN WI-FI Y AJUSTES" };
        const char *p1[4] = { "francodealesandro/", "ESP32-S3-Touch-LCD-3.49-V2", "BASADO EN PHOSPHOR, GPL-3.0:", "github.com/melihkoray/phosphor" };
        const char **p = pg ? p1 : p0;
        const char *title = pg ? "REPOSITORIO GITHUB" : "ACTUALIZAR", *corner = pg ? "2/2" : "1/2";
        vfd::text(title, 226, 14, 2, vfd::HOT_INK);
        vfd::text(corner, 626 - vfd::textWidth(corner, 2), 14, 2, vfd::DIM_INK);
        for (int i = 0; i < 4; i++) vfd::text(p[i], 226, 46 + i * 28, 2, i == 0 ? vfd::LIT_INK : vfd::DIM_INK);
        vfd::text("< DESLIZA: VOLVER", 226, 152, 2, t == 2 ? vfd::LIT_INK : vfd::DIM_INK);
        vfd::rect(206, 0, 1, 172, vfd::GHOST);
        const char *items[] = { "TEMA", "RELOJ", "UNIDADES", "IDIOMA", "ACERCA DE" };
        for (int i = 0; i < 5; i++) vfd::text(items[i], 16, 24 + i * 30, 2, i == 4 ? vfd::HOT_INK : vfd::DIM_INK);
        theme::decorate();
        char pth[256]; snprintf(pth, sizeof pth, "%s/%s-acerca-%d.ppm", argv[2], NOMBRE[t], pg + 1);
        FILE *f = fopen(pth, "wb"); fprintf(f, "P6\n%d %d\n255\n", vfd::W, vfd::H);
        for (int i = 0; i < vfd::W * vfd::H; i++) { int r, g, b; rgb(canvas[i], r, g, b); fputc(r, f); fputc(g, f); fputc(b, f); }
        fclose(f);
      }
    }
    return 0;
  }
  fprintf(stderr, "uso: cumple_host tabla|contraste|render <dir>\n");
  return 2;
}

// Stub: Theme.cpp avisa a las escenas de pixel art (Px.cpp, que no se compila acá) del cambio de estilo.
namespace px { void setTheme(Theme) {} }
