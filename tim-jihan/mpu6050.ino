#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

float pitch = 0;
float roll = 0;

unsigned long previousTime;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (!mpu.begin()) {
    Serial.println("MPU6050 gagal!");
    while (1);
  }

  previousTime = millis();
}

void loop() {

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  unsigned long currentTime = millis();
  float dt = (currentTime - previousTime) / 1000.0;
  previousTime = currentTime;

  // Accelerometer angle
  float accPitch =
      atan2(-a.acceleration.x,
      sqrt(a.acceleration.y * a.acceleration.y +
           a.acceleration.z * a.acceleration.z))
      * 180 / PI;

  float accRoll =
      atan2(a.acceleration.y,
            a.acceleration.z)
      * 180 / PI;

  // Gyroscope (rad/s -> deg/s)
  float gyroX = g.gyro.x * 180 / PI;
  float gyroY = g.gyro.y * 180 / PI;

  // Complementary Filter
  roll =
      0.98 * (roll + gyroX * dt)
      + 0.02 * accRoll;

  pitch =
      0.98 * (pitch + gyroY * dt)
      + 0.02 * accPitch;

  Serial.print("Roll: ");
  Serial.print(roll);

  Serial.print(" Pitch: ");
  Serial.println(pitch);

  delay(10);
}