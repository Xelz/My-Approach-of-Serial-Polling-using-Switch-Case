#include <Arduino.h>
#include "driver/uart.h"
#include "Task.h"
#include "DataHandling.h"

#define SerialBaud 9600



void setup() {
  Serial.begin(SerialBaud);

  static WiFiCredentials creds = {"MyNet2","Phayatha1"};

  xTaskCreate(
    HighLowTask,          /* Task function. */
    "HighLowTask",       /* name of task. */
    10000,               /* Stack size of task */
    NULL,                /* parameter of the task */
    1,                   /* priority of the task */
    &HighLowJa);        /* Task handle to keep track of created task */

  xTaskCreate(
    WiFiConnectTask,    /* Task function. */
    "WiFiConnectTask",  /* name of task. */
    10000,              /* Stack size of task */
    &creds,             /* parameter of the task */
    2,                  /* priority of the task */
    &WiFiConnectHandling); /* Task handle to keep track of created task */

    xTaskCreate(
    LDRToggle_HighLowTask, /* Task function. */
    "LDRToggle_HighLowTask", /* name of task. */
    10000, /* Stack size of task */
    NULL, /* parameter of the task */
    1, /* priority of the task */
    &LDRinputHandling); /* Task handle to keep track of created task */
}

void loop() {
  while(Serial.available() > 0){
  uint8_t inByte = Serial.read();
  SerialPolling(inByte);
  }
}

