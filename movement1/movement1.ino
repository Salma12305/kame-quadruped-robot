#include <WiFi.h>
#include <ESP32Servo.h>

// Replace with your Wi-Fi credentials


// Servo objects for 8 motors
Servo UpRight;        // pin 5
Servo UpLeft;         // pin 16
Servo DownRight;      // pin 18
Servo DownLeft;       // pin 19

Servo UpRight_Leg;    // pin 21
Servo UpLeft_Leg;     // pin 22
Servo DownRight_Leg;  // pin 23
Servo DownLeft_Leg;   // pin 25

int UpRight_Pin = 13;
int UpLeft_Pin = 14;
int DownRight_Pin = 27;
int DownLeft_Pin = 26;
int UpRight_Leg_Pin = 25;
int UpLeft_Leg_Pin = 33;
int DownRight_Leg_Pin = 32;
int DownLeft_Leg_Pin = 34;

// Home position
int homePos = 90;

// Movement constants
int LIFT_ANGLE_A = 10;
int LIFT_ANGLE_B = 115; 
int LIFT_ANGLE_B_UpLeft= 125;
int LIFT_ANGLE_B_DownLeft=125;
int HOME_ANGLE_DownLeft = 70;
int HOME_ANGLE = 90;
int HOME_ANGLE_UpLeft = 70; 
int STEP_FORWARD = 120;
int STEP_BACKWARD = 60;
int STEP_FORWARD_UpRight = 80;
int STEP_BACKWARD_UpRight = 30;
int SWING_TIME = 300;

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

void walkForward(int steps, int speed) {
  int current_SWING_TIME = speed;

  for (int i = 0; i < steps; i++) {
    UpRight_Leg.write(LIFT_ANGLE_A);
    DownLeft_Leg.write(HOME_ANGLE_DownLeft);
    delay(current_SWING_TIME / 3);

    UpRight.write(STEP_BACKWARD_UpRight);
    DownLeft.write(STEP_FORWARD);
    delay(current_SWING_TIME * 2 / 3);

    UpRight_Leg.write(HOME_ANGLE);
    DownLeft_Leg.write(LIFT_ANGLE_B_DownLeft);
    delay(current_SWING_TIME);

    UpLeft.write(STEP_BACKWARD);
    DownRight.write(STEP_FORWARD);
    delay(current_SWING_TIME);

    UpLeft_Leg.write(LIFT_ANGLE_B_UpLeft);
    DownRight_Leg.write(HOME_ANGLE);
    delay(current_SWING_TIME / 3);

    UpLeft.write(STEP_FORWARD);
    DownRight.write(STEP_BACKWARD);
    delay(current_SWING_TIME * 2 / 3);

    UpLeft_Leg.write(HOME_ANGLE_UpLeft);
    DownRight_Leg.write(LIFT_ANGLE_A);
    delay(current_SWING_TIME);

    UpRight.write(STEP_FORWARD_UpRight);
    DownLeft.write(STEP_BACKWARD);
    delay(current_SWING_TIME);
  }
  // Optional to return to stand after steps
  // stand();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Attach servos
  UpRight.attach(UpRight_Pin, 500, 2400);
  UpLeft.attach(UpLeft_Pin, 500, 2400);
  DownRight.attach(DownRight_Pin, 500, 2400);
  DownLeft.attach(DownLeft_Pin, 500, 2400);

  UpRight_Leg.attach(UpRight_Leg_Pin, 500, 2400);
  UpLeft_Leg.attach(UpLeft_Leg_Pin, 500, 2400);
  DownRight_Leg.attach(DownRight_Leg_Pin, 500, 2400);
  DownLeft_Leg.attach(DownLeft_Leg_Pin, 500, 2400);

  // Set initial servo positions
  UpRight.write(80);
  UpLeft.write(80);
  DownRight.write(60);
  DownLeft.write(120);

  UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);



void loop() {
  WiFiClient client = server.available();  // Listen for incoming clients

  if (client) {
    Serial.println("New Client connected");
    String currentLine = "";
    String stepsStr = "";
    bool isPost = false;
    int contentLength = 0;
    int readLen = 0;

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        //Serial.write(c);

        // Read POST data
        if (isPost) {
          stepsStr += c;
          readLen++;
          if (readLen >= contentLength) {
            isPost = false;
            break;
          }
        }

        currentLine += c;

        // Detect end of HTTP header
        if (currentLine.endsWith("\r\n\r\n")) {
          // Check if POST
          if (currentLine.indexOf("POST /") >= 0) {
            isPost = true;

            // Find Content-Length
            int idx = currentLine.indexOf("Content-Length: ");
            if (idx >= 0) {
              int endIdx = currentLine.indexOf("\r\n", idx);
              String lenStr = currentLine.substring(idx + 16, endIdx);
              contentLength = lenStr.toInt();
            }
            stepsStr = "";
            readLen = 0;
          }
          break;
        }
      }
    }

    // Parse steps from POST body (format: steps=NUMBER)
    int steps = 0;
    if (stepsStr.length() > 0) {
      int eqIdx = stepsStr.indexOf('=');
      if (eqIdx >= 0) {
        steps = stepsStr.substring(eqIdx + 1).toInt();
      }
    }

    Serial.print("Timer received: ");
    Serial.print(steps);
    Serial.println(" steps");

    // Run the walk function
    if (steps > 0) {
      walkForward(steps, 400);
    }

   
  }
}
