#pragma once
// regalo-donato: página "CUMPLE" (saludo, edad, días de partida, fondo por estilo). Archivo nuevo, GPL-3.0 como el resto.
#include <stdint.h>

// Un cuadro. Fecha local; tema = theme::Id (0 VFD, 1 C64, 2 Amiga, 3 2600); ms = millis().
void Cumple_Draw(int anio, int mes, int dia, int tema, uint32_t ms);
void Cumple_Hold(uint32_t ms);  // lluvia de confeti por 3 s
bool Cumple_Busy(uint32_t ms);  // true mientras hay confeti (pide cuadros más rápidos)

// Para las pruebas en la PC (tools/test-cumple.sh): solo el fondo, y los colores de texto de cada estilo (RGB565).
struct CumpleTintas {
  uint16_t principal, acento, secundaria, halo_principal, halo_acento;
};
void Cumple_Fondo(int tema);
CumpleTintas Cumple_Tintas(int tema);
