#include <TinyGPS++.h>

TinyGPSPlus gps;
HardwareSerial GPSSerial(2);

// RX=16 TX=17
#define GPS_RX 16
#define GPS_TX 17

struct Waypoint {
  double lat;
  double lon;
};

Waypoint checkpoints[] = {
  {-7.654321, 111.123456}, // Checkpoint 1
  {-7.655500, 111.125000}  // Checkpoint 2
};

const int totalCheckpoints = 2;
int currentCheckpoint = 0;

void setup() {
  Serial.begin(115200);

  GPSSerial.begin(
    9600,
    SERIAL_8N1,
    GPS_RX,
    GPS_TX
  );

  Serial.println("GPS Navigation Started");
}

void loop() {

  while (GPSSerial.available()) {
    gps.encode(GPSSerial.read());
  }

  if (gps.location.isUpdated()) {

    double currentLat = gps.location.lat();
    double currentLon = gps.location.lng();

    double targetLat =
      checkpoints[currentCheckpoint].lat;

    double targetLon =
      checkpoints[currentCheckpoint].lon;

    double distance =
      TinyGPSPlus::distanceBetween(
        currentLat,
        currentLon,
        targetLat,
        targetLon
      );

    double bearing =
      TinyGPSPlus::courseTo(
        currentLat,
        currentLon,
        targetLat,
        targetLon
      );

    Serial.println("==============");

    Serial.print("Current Lat: ");
    Serial.println(currentLat, 6);

    Serial.print("Current Lon: ");
    Serial.println(currentLon, 6);

    Serial.print("Target CP: ");
    Serial.println(currentCheckpoint + 1);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" m");

    Serial.print("Bearing: ");
    Serial.print(bearing);
    Serial.println(" deg");

    // Jika sudah dekat waypoint
    if (distance < 3) {

      Serial.print(
        "Checkpoint "
      );

      Serial.print(
        currentCheckpoint + 1
      );

      Serial.println(
        " Reached!"
      );

      currentCheckpoint++;

      if (
        currentCheckpoint >=
        totalCheckpoints
      ) {

        Serial.println(
          "Mission Complete!"
        );

        while (1);
      }
    }
  }
}