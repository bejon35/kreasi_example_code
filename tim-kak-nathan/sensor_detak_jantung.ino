#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 particleSensor;

long lastBeat = 0;
float bpm = 0;

void setup() {

  Serial.begin(115200);

  Wire.begin(8, 9);

  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {

    Serial.println("MAX30102 tidak ditemukan!");
    
    while (1);
  }

  particleSensor.setup();

  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeGreen(0);

  Serial.println("Tempelkan jari pada sensor...");
}

void loop() {

  long irValue = particleSensor.getIR();

  if (checkForBeat(irValue)) {

    long delta = millis() - lastBeat;

    lastBeat = millis();

    bpm = 60.0 / (delta / 1000.0);

    Serial.print("Detak Jantung: ");
    Serial.print(bpm);
    Serial.println(" BPM");
  }

  delay(10);
}