#include <WiFi.h>
#include <WiFiServer.h>
#include <ESP32Servo.h>

// --- WiFi Setup ---
const char* ssid = "";          // replace with your Wi-Fi SSID
const char* password = "";        // replace with your Wi-Fi password
WiFiServer server(8080);

// Dance trigger flag
bool shouldDance = false;

// --- Servo Definitions ---
Servo UpRight;
Servo UpLeft;
Servo DownRight;
Servo DownLeft;

Servo UpRight_Leg;
Servo UpLeft_Leg;
Servo DownRight_Leg;
Servo DownLeft_Leg;

int UpRight_Pin = 13;
int UpLeft_Pin = 14;
int DownRight_Pin = 27;
int DownLeft_Pin = 26;
int UpRight_Leg_Pin = 25;
int UpLeft_Leg_Pin = 33;
int DownRight_Leg_Pin = 32;
int DownLeft_Leg_Pin = 5;

int homePos = 90;  // starting position

// --- Define Constants ---
int LIFT_ANGLE_A = 10;
int LIFT_ANGLE_B = 115;
int LIFT_ANGLE_B_UpLeft = 125;
int LIFT_ANGLE_B_DownLeft = 125;
int HOME_ANGLE_DownLeft = 70;
int HOME_ANGLE = 90;
int HOME_ANGLE_UpLeft = 70;
int STEP_FORWARD = 120;
int STEP_BACKWARD = 60;
int STEP_FORWARD_UpRight = 80;
int STEP_BACKWARD_UpRight = 30;
int SWING_TIME = 300;

// --- Movement Functions ---
void stand() {
  UpRight.write(HOME_ANGLE);
  UpLeft.write(HOME_ANGLE);
  DownRight.write(HOME_ANGLE);
  DownLeft.write(HOME_ANGLE);

  UpRight_Leg.write(HOME_ANGLE);
  UpLeft_Leg.write(HOME_ANGLE);
  DownRight_Leg.write(HOME_ANGLE);
  DownLeft_Leg.write(HOME_ANGLE);
  delay(500);
}

// --- Dance Function ---
void dance() {
  Serial.println("Dancing!");

  UpRight_Leg.write(100);
  UpLeft_Leg.write(20);
  DownRight_Leg.write(100);
  DownLeft_Leg.write(50);
  delay(1000);

  UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);
  delay(1000);

  UpRight_Leg.write(100);
  UpLeft_Leg.write(20);
  DownRight_Leg.write(100);
  DownLeft_Leg.write(50);
  delay(1000);

  UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);
  delay(1000);

  UpRight_Leg.write(100);
  UpLeft_Leg.write(20);
  DownRight_Leg.write(100);
  DownLeft_Leg.write(50);
  delay(1000);

  UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);
  delay(1000);
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // WiFi connect
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nServo ESP32 connected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  server.begin();

  // Attach servos
  UpRight.attach(UpRight_Pin, 500, 2400);
  UpLeft.attach(UpLeft_Pin, 500, 2400);
  DownRight.attach(DownRight_Pin, 500, 2400);
  DownLeft.attach(DownLeft_Pin, 500, 2400);

  UpRight_Leg.attach(UpRight_Leg_Pin, 500, 2400);
  UpLeft_Leg.attach(UpLeft_Leg_Pin, 500, 2400);
  DownRight_Leg.attach(DownRight_Leg_Pin, 500, 2400);
  DownLeft_Leg.attach(DownLeft_Leg_Pin, 500, 2400);

  // Initial positions
  UpRight.write(80);
  UpLeft.write(80);
  DownRight.write(60);
  DownLeft.write(120);

  UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);

  delay(2000);
}

// --- Loop ---
void loop() {

  // Listen for camera messages
  WiFiClient client = server.available();

  if (client) {
    String msg = client.readStringUntil('\n');
    msg.trim();

    if (msg == "PERSON") {
      Serial.println("Person detected! Trigger dance.");
      shouldDance = true;
    }

    client.stop();
  }

  // Run dance if triggered
  if (shouldDance) {
    dance();
    shouldDance = false;
  }

  // Stay responsive
  delay(10);
}
