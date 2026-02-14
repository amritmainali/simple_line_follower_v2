#include "variables.h"



void setup() {
  Serial.begin(9600);

  // IR control pin
  pinMode(IR_PIN, OUTPUT);
  digitalWrite(IR_PIN, HIGH);   // Turn IR LEDs ON

  pinMode(callibrateButton, INPUT_PULLUP);
  
  // LED Pins
  pinMode(8, OUTPUT); 
  pinMode(13, OUTPUT);

  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){
    A0, A1, A2, A3, A4, A5, A6, A7
  }, NUM_SENSORS);

  delay(1000);
  Serial.println("Press Calibrate Button to start calibration...");
}

void loop() {
  // Wait for Calibrate Button
 delay(10000);
  Serial.println("Calibrating...");
  // Calibrate
  motor1.drive(120);
  motor2.drive(-120);
  for (int i = 0; i < 200; i++) {


    qtr.calibrate();
    delay(10);
  }
  motor1.drive(0);
  motor2.drive(0);

  calculateThresholds();
  Serial.println("Calibration Done!");

  // Wait for Go Button
  delay(5000);
  Serial.println("Go!");

  // Simple Line Follow Loop
  while (1) {
    linefollow();
  }
}
