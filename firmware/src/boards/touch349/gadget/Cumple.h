#pragma once
// regalo-donato: página "CUMPLE" (saludo, edad en días, mensajes de la familia). Archivo nuevo, GPL-3.0 como el resto.
#include "../../../core/Board.h"

void Cumple_Draw(const DateTime &now);  // un cuadro (llamar cada ~100 ms)
void Cumple_Tap();                      // pasa al mensaje siguiente
void Cumple_Hold();                     // lluvia de confeti
bool Cumple_Busy();                     // true mientras hay confeti (pide cuadros más rápidos)
