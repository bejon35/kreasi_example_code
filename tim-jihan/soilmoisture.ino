#define SOIL_PIN 34

void setup() {
  Serial.begin(115200);
}

void loop() {

  int soilValue = analogRead(SOIL_PIN);

  Serial.print("Nilai Soil Moisture: ");
  Serial.println(soilValue);

  delay(1000);
}