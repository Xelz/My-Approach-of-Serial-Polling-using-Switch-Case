#include <Arduino.h>
#define SerialBaud 9600

#define FrameSize 5
uint8_t input[FrameSize];

byte indexFrame = 0;

enum State{
  SOF,
  ADDR,
  FEATURE,
  FUNC,
  REOF 
};

State state = SOF;
uint8_t frame[5];

void SerialPolling();

void setup() {
  Serial.begin(SerialBaud);
  delay(500);
}

void loop() {
  SerialPolling();
}

void SerialPolling(){
  while(Serial.available() > 0){
    uint8_t inByte = Serial.read();

    switch (state) {
      case SOF: 
        if (inByte == 0x96) {
          frame[0] = inByte;
          indexFrame = 1;
          state = ADDR;
        }
        break;
      case ADDR: 
        frame[indexFrame++] = inByte;
        switch (inByte) {
          case 0x33:
            Serial.println("Address 0x33");
            state = FEATURE;
            break;
          default:
            Serial.print("Unknown Address: ");
            Serial.println(inByte, HEX);
            state = SOF;
            indexFrame = 0;
            break;
        }
        break;
      case FEATURE: 
        frame[indexFrame++] = inByte;
        switch (inByte) {
          case 0x01:
            Serial.println("Feature 0x01");
            state = FUNC;
            break;
          case 0x02:
            Serial.println("Feature 0x02");
            state = FUNC;
            break;
          case 0x03:
            Serial.println("Feature 0x03");
            state = FUNC;
            break;
          default:
            Serial.print("Unknown Feature: ");
            Serial.println(inByte, HEX);
            state = SOF;
            indexFrame = 0;
            break;
        }
        break;
      case FUNC:
        frame[indexFrame++] = inByte;
        switch (inByte) {
          case 0x01:
            Serial.println("Funct 0x01");
            state = REOF;
            break;
          case 0x02:
            Serial.println("Funct 0x02");
            state = REOF;
            break;
          case 0x03:
            Serial.println("Funct 0x03");
            state = REOF  ;
            break;
          default:
            Serial.print("Unknown Funct: ");
            Serial.println(inByte, HEX);
            state = SOF;
            indexFrame = 0;
            break;
        }
        break;
      case REOF: 
        frame[indexFrame++] = inByte;
        if (inByte == 0x69) {
          Serial.println("Start Interpretation");
        } else {
          Serial.print("Unknown REOF: ");
          Serial.println(inByte, HEX);
        }
        state = SOF;
        indexFrame = 0;
        break;

    }
  }
  
}