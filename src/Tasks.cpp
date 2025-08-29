#include "Task.h"
#include <WiFi.h>

TaskHandle_t HighLowJa = NULL;
TaskHandle_t WiFiConnectHandling = NULL;
TaskHandle_t LDRinputHandling = NULL;


void HighLowTask(void* pvParameters){
    int core = xPortGetCoreID();
    for (;;){
        // Serial.print("Running on core: ");
        // Serial.println(core);
        pinMode(25, OUTPUT);
        digitalWrite(25, HIGH);
        // Serial.println("LED ON");
        vTaskDelay(500 / portTICK_PERIOD_MS);
        digitalWrite(25, LOW);
        // Serial.println("LED OFF");
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}

void WiFiConnectTask(void* pvParameters) {
    WiFiCredentials* cred = (WiFiCredentials*)pvParameters;

    WiFi.begin(cred->ssid, cred->password);

    while (WiFi.status() != WL_CONNECTED) {
        Serial.println("Connecting to WiFi...");
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    Serial.println("WiFi connected");
    vTaskDelete(NULL);
}

void LDRToggle_HighLowTask(void* pvParameters) {
    for (;;) {
        pinMode(34, INPUT);
        digitalRead(34);
        vTaskDelay(100 / portTICK_PERIOD_MS);
        if (digitalRead(34) == HIGH) {
            vTaskSuspend(HighLowJa);
        } else {
            vTaskResume(HighLowJa);
        }
    }
    vTaskDelay(5000/ portTICK_PERIOD_MS);
}