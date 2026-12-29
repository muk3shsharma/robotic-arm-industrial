// Robotic arm, DC gear motor version: Arduino Mega 2560 + 3x L298 + pots + FSR
// Commands (9600 baud, newline ended): J<0-5>+  J<0-5>-  S
// A joint moves only while its command keeps arriving (dead-man timeout).
const byte N = 6;                                  // joints 0-4, gripper = 5
const byte EN[N]  = {2, 3, 4, 5, 6, 7};
const byte IN1[N] = {22, 24, 26, 28, 30, 32};
const byte IN2[N] = {23, 25, 27, 29, 31, 33};
const byte POT[N] = {A0, A1, A2, A3, A4, A5};
const byte FSR = A6;

// Calibrate these for your arm. "+" must INCREASE the pot reading.
const int POT_MIN[N] = {50, 50, 50, 50, 50, 50};
const int POT_MAX[N] = {970, 970, 970, 970, 970, 970};
const int SPEED = 160;                             // PWM 0-255
const int FORCE_LIMIT = 600;                       // stops gripper closing ("+")
const unsigned long TIMEOUT_MS = 300;

int dir[N] = {0};
unsigned long lastCmd[N] = {0};
char buf[8];
byte len = 0;

void drive(byte j, int d) {
  dir[j] = d;
  digitalWrite(IN1[j], d > 0);
  digitalWrite(IN2[j], d < 0);
  analogWrite(EN[j], d ? SPEED : 0);
}

void handle(const char *c) {
  if (c[0] == 'S') { for (byte j = 0; j < N; j++) drive(j, 0); return; }
  if (c[0] != 'J' || c[1] < '0' || c[1] >= '0' + N) return;
  if (c[2] != '+' && c[2] != '-') return;
  byte j = c[1] - '0';
  lastCmd[j] = millis();
  drive(j, c[2] == '+' ? 1 : -1);
}

void setup() {
  Serial.begin(9600);
  for (byte j = 0; j < N; j++) {
    pinMode(EN[j], OUTPUT); pinMode(IN1[j], OUTPUT); pinMode(IN2[j], OUTPUT);
    drive(j, 0);
  }
}

void loop() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n') { buf[len] = 0; if (len) handle(buf); len = 0; }
    else if (len < sizeof(buf) - 1) buf[len++] = ch;
  }

  int force = analogRead(FSR);
  for (byte j = 0; j < N; j++) {
    int p = analogRead(POT[j]);
    if (dir[j] && (millis() - lastCmd[j] > TIMEOUT_MS ||
        (dir[j] > 0 && p >= POT_MAX[j]) || (dir[j] < 0 && p <= POT_MIN[j]) ||
        (j == 5 && dir[j] > 0 && force >= FORCE_LIMIT)))
      drive(j, 0);
  }

  static unsigned long lastSend = 0;
  if (millis() - lastSend >= 200) {                // telemetry: D,p0..p5,force
    lastSend = millis();
    Serial.print("D");
    for (byte j = 0; j < N; j++) { Serial.print(','); Serial.print(analogRead(POT[j])); }
    Serial.print(','); Serial.println(force);
  }
}
