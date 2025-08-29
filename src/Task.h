#ifndef TASK
#define TASK

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <Arduino.h>

void HighLowTask(void *pvParameters);
extern TaskHandle_t HighLowJa;

void LDRToggle_HighLowTask(void* pvParameters);
extern TaskHandle_t LDRinputHandling;

void WiFiConnectTask(void *pvParameters);
extern TaskHandle_t WiFiConnectHandling;

struct WiFiCredentials {
    const char* ssid;
    const char* password;
};

#endif