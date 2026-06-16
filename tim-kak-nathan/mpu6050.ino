#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup() {

  Serial.begin(115200);

  Wire.begin(8, 9);

  mpu.initialize();

  if(mpu.testConnection()) {
    Serial.println("MPU6050 OK");
  }
  else {
    Serial.println("MPU6050 Gagal");
  }
}

void loop() {

  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(
    &ax, &ay, &az,
    &gx, &gy, &gz
  );

  Serial.print("AX: ");
  Serial.println(ax);

  delay(500);
}