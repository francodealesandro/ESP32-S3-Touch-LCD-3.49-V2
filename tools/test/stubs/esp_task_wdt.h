#pragma once
typedef struct { unsigned timeout_ms; bool trigger_panic; } esp_task_wdt_config_t;
inline int esp_task_wdt_reconfigure(const esp_task_wdt_config_t *) { return 0; }
inline int esp_task_wdt_init(const esp_task_wdt_config_t *) { return 0; }
inline int esp_task_wdt_add(void *) { return 0; }
inline int esp_task_wdt_reset() { return 0; }
#define ESP_OK 0
