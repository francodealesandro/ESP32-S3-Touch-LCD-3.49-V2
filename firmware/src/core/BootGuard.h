#pragma once
// regalo-donato: protección contra bucles de reinicio y registro por etapas del arranque.
// Cuenta los arranques seguidos que no llegaron a 60 s de uptime (en memoria RTC, que sobrevive a los reinicios por software,
// pánico y watchdog, pero no a cortar la corriente). Con 3 seguidos arranca en MODO SEGURO: sin lista de ajustes guardada (valores por
// defecto, no escribe), sin migración, sin radio ni audio, sin clima ni aviso de versión, en la página del reloj.

void BootGuard_Begin();                // lo primero de setup(): cuenta, decide y escribe en el puerto serie el motivo del reinicio
bool BootGuard_Safe();                 // true = modo seguro en este arranque
int BootGuard_Fails();                 // arranques fallidos seguidos antes de este
void BootGuard_Stage(const char *what);  // línea de log "[boot +ms] etapa" (arranque -> ajustes -> Wi-Fi -> radio -> UI)
void BootGuard_Tick();                 // llamar seguido (loop y portal Wi-Fi): a los 60 s de uptime borra la cuenta
