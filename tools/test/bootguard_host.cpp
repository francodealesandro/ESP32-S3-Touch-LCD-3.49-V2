// regalo-donato: prueba en la PC de BootGuard (compila el BootGuard.cpp REAL con stubs de ESP-IDF). La memoria RTC se simula con las
// variables estáticas del propio módulo: viven mientras dura el proceso, igual que sobreviven a un reinicio por software en la placa.
#include <Arduino.h>
#include <esp_system.h>
#include "../../firmware/src/core/BootGuard.h"
static int fallos = 0;
static void check(bool ok, const char *que) { printf("  %s  %s\n", ok ? "OK " : "MAL", que); if (!ok) fallos++; }
static void arranque(esp_reset_reason_t r, unsigned long vive_ms)  // un arranque que dura vive_ms antes de morir
{
  stub_reason() = r; stub_millis() = 0;
  BootGuard_Begin();
  for (unsigned long t = 0; t <= vive_ms; t += 5000) { stub_millis() = t; BootGuard_Tick(); }
}
int main()
{
  printf("\n== 1) encendido normal\n");
  arranque(ESP_RST_POWERON, 90000); check(!BootGuard_Safe() && BootGuard_Fails() == 0, "primer arranque: no es modo seguro");
  printf("\n== 2) bucle de pánicos de 3 s cada uno\n");
  arranque(ESP_RST_PANIC, 3000); check(!BootGuard_Safe() && BootGuard_Fails() == 0, "arranque 1 tras estable: sin fallos previos");
  arranque(ESP_RST_PANIC, 3000); check(!BootGuard_Safe() && BootGuard_Fails() == 1, "arranque 2: 1 fallo previo, todavía normal");
  arranque(ESP_RST_PANIC, 3000); check(!BootGuard_Safe() && BootGuard_Fails() == 2, "arranque 3: 2 fallos previos, todavía normal");
  arranque(ESP_RST_PANIC, 3000); check(BootGuard_Safe() && BootGuard_Fails() == 3, "arranque 4: 3 fallos seguidos => MODO SEGURO");
  printf("\n== 3) el modo seguro sobrevive 60 s => la cuenta se borra\n");
  arranque(ESP_RST_PANIC, 70000); check(BootGuard_Safe(), "ese arranque era seguro (4 fallos previos)");
  arranque(ESP_RST_SW, 3000); check(!BootGuard_Safe() && BootGuard_Fails() == 0, "el siguiente vuelve a ser normal");
  printf("\n== 4) un arranque largo que después se cuelga no cuenta\n");
  arranque(ESP_RST_TASK_WDT, 65000); arranque(ESP_RST_TASK_WDT, 65000); arranque(ESP_RST_TASK_WDT, 65000);
  arranque(ESP_RST_TASK_WDT, 65000); check(!BootGuard_Safe() && BootGuard_Fails() == 0, "reinicios cada 65 s no activan el modo seguro");
  printf("\n== 5) cortar la corriente borra todo\n");
  arranque(ESP_RST_PANIC, 3000); arranque(ESP_RST_PANIC, 3000); arranque(ESP_RST_PANIC, 3000);
  arranque(ESP_RST_POWERON, 3000); check(!BootGuard_Safe() && BootGuard_Fails() == 0, "tras un encendido la cuenta vuelve a cero");
  printf("\nBOOTGUARD: %s\n", fallos ? "FALLAS" : "todo bien");
  return fallos ? 1 : 0;
}
