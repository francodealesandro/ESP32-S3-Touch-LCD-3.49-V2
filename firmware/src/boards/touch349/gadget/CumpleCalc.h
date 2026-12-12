#pragma once
// regalo-donato: cuenta de edad y días hasta el próximo cumpleaños. Sin dependencias (ni Arduino): se prueba en la
// PC con tools/test-cumple.sh. La fecha es la local del equipo (RTC/NTP en UTC-3 para Argentina).

struct CumpleCuenta {
  bool valida;         // false = no hay hora confiable: NO mostrar números
  bool es_cumple;      // hoy es el cumpleaños
  bool saludo;         // del cumpleaños (10/12) al 31/12
  int edad;            // años cumplidos
  long dias_vividos;   // días desde el nacimiento
  int dias_faltan;     // días hasta el próximo cumple (0 el mismo día)
  int xp;              // 0..100: avance entre el último cumple y el próximo (100 el día del cumple)
};

// Días desde 1970-01-01 de una fecha civil (algoritmo de Howard Hinnant; sin zonas horarias ni librerías).
inline long cumple_dias_civil(int y, int m, int d)
{
  y -= m <= 2;
  long era = (y >= 0 ? y : y - 399) / 400;
  long yoe = y - era * 400;
  long doy = (153L * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + doe - 719468;
}

inline bool cumple_fecha_valida(int y, int m, int d)
{
  if (y < 2026 || y > 2099 || m < 1 || m > 12 || d < 1) return false;  // el RTC sin pila marca 2000 o 1970; el equipo es de 2026
  static const int DIM[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  int dim = DIM[m - 1] + (m == 2 && (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)));
  return d <= dim;
}

inline CumpleCuenta cumple_calcular(int y, int m, int d, int nac_y, int nac_m, int nac_d)
{
  CumpleCuenta c = { false, false, false, 0, 0, 0, 0 };
  if (!cumple_fecha_valida(y, m, d)) return c;
  c.valida = true;
  c.es_cumple = m == nac_m && d == nac_d;
  bool ya = m > nac_m || (m == nac_m && d >= nac_d);  // ya cumplió este año (o cumple hoy)
  c.saludo = ya && m == nac_m;
  c.edad = y - nac_y - (ya ? 0 : 1);
  long hoy = cumple_dias_civil(y, m, d);
  c.dias_vividos = hoy - cumple_dias_civil(nac_y, nac_m, nac_d);
  int anio_ult = ya ? y : y - 1;
  long ultimo = cumple_dias_civil(anio_ult, nac_m, nac_d), proximo = cumple_dias_civil(anio_ult + 1, nac_m, nac_d);
  c.dias_faltan = c.es_cumple ? 0 : (int)(proximo - hoy);
  c.xp = c.es_cumple ? 100 : (int)((hoy - ultimo) * 100L / (proximo - ultimo));
  return c;
}
