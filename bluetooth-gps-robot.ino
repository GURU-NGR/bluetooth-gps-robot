#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// Bluetooth module (HC-05)
SoftwareSerial BTSerial(2, 3);  // RX, TX for Bluetooth

// GPS module
SoftwareSerial GPSSerial(4, 1); // RX, TX for GPS
TinyGPSPlus gps;

// Motor control pins
#define ENA 5
#define IN1 7
#define IN2 8
#define ENB 6
#define IN3 9
#define IN4 10

// Initial reference GPS coordinates
double refLat = 0.0, refLon = 0.0;
double refX = 0.0, refY = 0.0;
bool gpsInitialized = false;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  GPSSerial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  Serial.println("Slave Ready to Receive");
}

void loop() {
  // Read GPS data and initialize reference point
  while (GPSSerial.available()) {
    gps.encode(GPSSerial.read());

    if (gps.location.isUpdated()) {
      double curLat = gps.location.lat();
      double curLon = gps.location.lng();

      if (!gpsInitialized) {
        // Set the initial reference point
        refLat = curLat;
        refLon = curLon;
        calculateXY(refLat, refLon, refLat, refLon, refX, refY);
        gpsInitialized = true;

        // Send Reference Position to Master
        BTSerial.print("Reference,");
        BTSerial.print(refX);
        BTSerial.print(",");
        BTSerial.println(refY);

        Serial.print("Reference Position: X=");
        Serial.print(refX);
        Serial.print(", Y=");
        Serial.println(refY);
      } else {
        // Calculate changes in X and Y
        double deltaX, deltaY;
        calculateXY(curLat, curLon, refLat, refLon, deltaX, deltaY);

        // Send change in position to Master
        BTSerial.print("Change,");
        BTSerial.print(deltaX);
        BTSerial.print(",");
        BTSerial.println(deltaY);

        Serial.print("Change in Position: ΔX=");
        Serial.print(deltaX);
        Serial.print(", ΔY=");
        Serial.println(deltaY);
      }
    }
  }

  // Read Bluetooth commands
  if (BTSerial.available()) {
    String command = BTSerial.readStringUntil('\n');
    command.trim();
    Serial.println("Received: " + command);

    String direction;
    int speed;
    int commaIndex = command.indexOf(',');

    if (commaIndex != -1) {
      direction = command.substring(0, commaIndex);
      speed = command.substring(commaIndex + 1).toInt();
    } else {
      direction = command;
      speed = 0;
    }

    if (direction == "FORWARD") {
      moveForward(speed);
    } else if (direction == "BACKWARD") {
      moveBackward(speed);
    } else if (direction == "LEFT") {
      turnLeft(speed);
    } else if (direction == "RIGHT") {
      turnRight(speed);
    } else {
      stopMotors();
    }
  }

  delay(100); // 0.1s delay
}

// Function to compute X, Y displacement (meters) using GPS coordinates
void calculateXY(double lat2, double lon2, double lat1, double lon1, double &x, double &y) {
  const double R = 6371000; // Earth radius in meters

  double dLat = (lat2 - lat1) * PI / 180.0;
  double dLon = (lon2 - lon1) * PI / 180.0;

  double a = sin(dLat / 2) * sin(dLat / 2) +
             cos(lat1 * PI / 180.0) * cos(lat2 * PI / 180.0) *
             sin(dLon / 2) * sin(dLon / 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));
  double distance = R * c;

  // Convert lat/lon to X, Y distances (Approximate projection)
  x = distance * cos(dLon);
  y = distance * sin(dLat);
}

// Motor control functions
void moveForward(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void moveBackward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void turnLeft(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed / 2);
  analogWrite(ENB, speed);
}

void turnRight(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed / 2);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
