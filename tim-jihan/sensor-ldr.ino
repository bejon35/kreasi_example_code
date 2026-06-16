#define LDR_PIN 34

void setup() {
  Serial.begin(115200);
}

void loop() {

  int ldrValue = analogRead(LDR_PIN);

  Serial.print("Nilai LDR: ");
  Serial.println(ldrValue);

  delay(500);
}