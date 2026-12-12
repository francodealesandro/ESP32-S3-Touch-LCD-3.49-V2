// regalo-donato: ver BootGuard.h
#include <Arduino.h>
#include <esp_attr.h>
#include <esp_system.h>
#include "BootGuard.h"
#include "state.h"
#include "Watchdog.h"

#define BOOTGUARD_MAGIC 0xB007D0D1u
#define BOOTGUARD_MAX_FAILS 3     // arranques seguidos que mueren antes de estabilizarse
#define BOOTGUARD_STABLE_MS 60000UL

RTC_NOINIT_ATTR static uint32_t rtc_magic;
RTC_NOINIT_ATTR static uint32_t rtc_fails;
RTC_NOINIT_ATTR static uint32_t rtc_unstable;  // 1 desde que arranca hasta que cumple 60 s

static bool safe_mode = false;
static uint32_t fails_before = 0;

void BootGuard_Begin()
{
  esp_reset_reason_t r = esp_reset_reason();
  if (r == ESP_RST_POWERON || rtc_magic != BOOTGUARD_MAGIC) {  // la RTC_NOINIT no vale tras cortar la corriente
    rtc_magic = BOOTGUARD_MAGIC;
    rtc_fails = 0;
    rtc_unstable = 0;
  } else if (rtc_unstable) {
    rtc_fails++;  // el arranque anterior murió antes de los 60 s
  } else {
    rtc_fails = 0;
  }
  rtc_unstable = 1;
  fails_before = rtc_fails;
  safe_mode = rtc_fails >= BOOTGUARD_MAX_FAILS;
  Serial.printf("\n[boot +%lu ms] %s | motivo del reinicio: %s (codigo %d) | arranques fallidos seguidos: %u | MODO SEGURO: %s\n",
                (unsigned long)millis(), FW_ID, Watchdog_ResetReason(), (int)r, (unsigned)fails_before, safe_mode ? "SI" : "no");
}

bool BootGuard_Safe() { return safe_mode; }
int BootGuard_Fails() { return (int)fails_before; }

void BootGuard_Stage(const char *what)
{
  Serial.printf("[boot +%lu ms] %s\n", (unsigned long)millis(), what);
}

void BootGuard_Tick()
{
  if (rtc_unstable && millis() > BOOTGUARD_STABLE_MS) {
    rtc_unstable = 0;
    rtc_fails = 0;
    Serial.printf("[boot +%lu ms] arranque estable (60 s): se borra la cuenta de reinicios\n", (unsigned long)millis());
  }
}
