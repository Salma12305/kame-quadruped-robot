#include <ESP32Servo.h>

Servo UpRight;  // pin 15
Servo UpLeft;  // pin 16
Servo DownRight;  // pin 17
Servo DownLeft;  // pin 18

Servo UpRight_Leg;  // pin 36 (0 is down)
Servo UpLeft_Leg;  // pin 37  (130 is down)
Servo DownRight_Leg;  // pin 38 (0 is down)
Servo DownLeft_Leg;  // pin 39 (130 is down)

int UpRight_Pin = 13;
int UpLeft_Pin = 14;
int DownRight_Pin = 27;
int DownLeft_Pin = 26;
int UpRight_Leg_Pin = 25;
int UpLeft_Leg_Pin = 33;
int DownRight_Leg_Pin = 32;
int DownLeft_Leg_Pin = 34;

int homePos = 90; 


void setup() {
  UpRight.attach(UpRight_Pin, 500, 2400);
  UpLeft.attach(UpLeft_Pin, 500, 2400);
  DownRight.attach(DownRight_Pin, 500, 2400);
  DownLeft.attach(DownLeft_Pin, 500, 2400);

  UpRight_Leg.attach(UpRight_Leg_Pin, 500, 2400);
  UpLeft_Leg.attach(UpLeft_Leg_Pin, 500, 2400);
  DownRight_Leg.attach(DownRight_Leg_Pin, 500, 2400);
  DownLeft_Leg.attach(DownLeft_Leg_Pin, 500, 2400);

  // Move all servos to home position at startup
  UpRight.write(80);
  UpLeft.write(80);
  DownRight.write(60);
  DownLeft.write(120);
  

   UpRight_Leg.write(60);
  UpLeft_Leg.write(homePos);
  DownRight_Leg.write(40);
  DownLeft_Leg.write(100);
}

void loop() {



  // Uncomment if you want to stop after one cycle:
  // while(true);
}