#include <Wire.h>
#include "MPU6050.h"
#include <Servo.h>

MPU6050 mpu;

Servo esc1, esc2, esc3, esc4;

// Bluetooth input
char btData;
int throttle = 1100;  // Base throttle
int escMin = 1000, escMax = 2000;

// PID variables
float errorPitch, errorRoll;
float prevErrorPitch = 0, prevErrorRoll = 0;
float integralPitch = 0, integralRoll = 0;
float Kp = 1.5, Ki = 0.01, Kd = 0.5;

// Target angles
float targetPitch = 0, targetRoll = 0;

void setup() {
  Serial.begin(9600);     // For Bluetooth (HC-05 default = 9600)
  Wire.begin();
  mpu.initialize();

  esc1.attach(3);
  esc2.attach(5);
  esc3.attach(6);
  esc4.attach(9);

  armMotors();
}

void loop() {
  // --- Read MPU6050 ---
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  float pitch = gx / 131.0;
  float roll  = gy / 131.0;

  // --- PID Pitch ---
  errorPitch = targetPitch - pitch;
  integralPitch += errorPitch;
  float derivativePitch = errorPitch - prevErrorPitch;
  float pidPitch = Kp * errorPitch + Ki * integralPitch + Kd * derivativePitch;
  prevErrorPitch = errorPitch;

  // --- PID Roll ---
  errorRoll = targetRoll - roll;
  integralRoll += errorRoll;
  float derivativeRoll = errorRoll - prevErrorRoll;
  float pidRoll = Kp * errorRoll + Ki * integralRoll + Kd * derivativeRoll;
  prevErrorRoll = errorRoll;

  // --- Mix Motors ---
  int m1 = throttle + pidPitch - pidRoll; // Front Left
  int m2 = throttle + pidPitch + pidRoll; // Front Right
  int m3 = throttle - pidPitch - pidRoll; // Rear Left
  int m4 = throttle - pidPitch + pidRoll; // Rear Right

  m1 = constrain(m1, escMin, escMax);
  m2 = constrain(m2, escMin, escMax);
  m3 = constrain(m3, escMin, escMax);
  m4 = constrain(m4, escMin, escMax);

  esc1.writeMicroseconds(m1);
  esc2.writeMicroseconds(m2);
  esc3.writeMicroseconds(m3);
  esc4.writeMicroseconds(m4);

  // --- Bluetooth Commands ---
  if (Serial.available()) {
    btData = Serial.read();

    if (btData == 'U') throttle += 20;     // Up
    if (btData == 'D') throttle -= 20;     // Down
    if (btData == 'F') targetPitch = 10;   // Forward tilt
    if (btData == 'B') targetPitch = -10;  // Backward tilt
    if (btData == 'L') targetRoll  = -10;  // Left tilt
    if (btData == 'R') targetRoll  = 10;   // Right tilt
    if (btData == 'S') {                   // Stop / Hover
      targetPitch = 0;
      targetRoll  = 0;
    }

    throttle = constrain(throttle, escMin, escMax);
  }
}

void armMotors() {
  esc1.writeMicroseconds(1000);
  esc2.writeMicroseconds(1000);
  esc3.writeMicroseconds(1000);
  esc4.writeMicroseconds(1000);
  delay(2000);
}
