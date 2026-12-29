// Robotic arm, servo version: Arduino Mega 2560 + 6 servos + FSR
// Same serial protocol as the DC version, so the same GUI works.
#include <Servo.h>

const byte N = 6;                                  // joints 0-4, gripper = 5
const byte PIN[N] = {8, 9, 10, 11, 12, 13};
const byte FSR = A6;
const int MIN_A[N] = {0, 15, 0, 0, 0, 20};         // calibrate for your arm
const int MAX_A[N] = {180, 165, 180, 180, 180, 100};
const int STEP_DEG = 2;                            // per command
const int FORCE_LIMIT = 600;                       // stops gripper closing ("+")

Servo servo[N];
int angle[N] = {90, 90, 90, 90, 90, 60};
char buf[8];
byte len = 0;

void handle(const char *c) {
  if (c[0] != 'J' || c[1] < '0' || c[1] >= '0' + N) return;   // S: servos hold
  if (c[2] != '+' && c[2] != '-') return;
  byte j = c[1] - '0';
  if (j == 5 && c[2] == '+' && analogRead(FSR) >= FORCE_LIMIT) return;
  angle[j] = constrain(angle[j] + (c[2] == '+' ? STEP_DEG : -STEP_DEG), MIN_A[j], MAX_A[j]);
  servo[j].write(angle[j]);
}

void setup() {
  Serial.begin(9600);
  for (byte j = 0; j < N; j++) { servo[j].write(angle[j]); servo[j].attach(PIN[j]); }
}

void loop() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n') { buf[len] = 0; if (len) handle(buf); len = 0; }
    else if (len < sizeof(buf) - 1) buf[len++] = ch;
  }
  static unsigned long lastSend = 0;
  if (millis() - lastSend >= 200) {                // D,angle0..angle5,force
    lastSend = millis();
    Serial.print("D");
    for (byte j = 0; j < N; j++) { Serial.print(','); Serial.print(angle[j]); }
    Serial.print(','); Serial.println(analogRead(FSR));
  }
}
