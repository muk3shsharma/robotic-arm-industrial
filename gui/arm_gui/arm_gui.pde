// Processing 3 control panel: 12 hold-to-move buttons + live readings
import processing.serial.*;

final int PORT_INDEX = 0;   // check the console list and change if needed
final String[] NAMES = {"Base", "Shoulder", "Elbow", "Wrist pitch", "Wrist roll", "Gripper"};
Serial port;
String[] values = {"-", "-", "-", "-", "-", "-", "-"};
int lastSend = 0;
boolean wasHeld = false;

void setup() {
  size(520, 420);
  printArray(Serial.list());
  if (Serial.list().length > PORT_INDEX) {
    port = new Serial(this, Serial.list()[PORT_INDEX], 9600);
    port.bufferUntil('\n');
  }
}

void draw() {
  background(30);
  fill(255); textAlign(LEFT, CENTER); textSize(16);
  text(port == null ? "No serial port found" : "Connected", 20, 20);
  String cmd = null;
  for (int j = 0; j < 6; j++) {
    int y = 50 + j * 52;
    fill(255); textAlign(LEFT, CENTER);
    text(NAMES[j], 20, y + 18);
    text(values[j], 430, y + 18);
    if (button(160, y, "-")) cmd = "J" + j + "-";
    if (button(290, y, "+")) cmd = "J" + j + "+";
  }
  fill(255); textAlign(LEFT, CENTER);
  text("Grip force: " + values[6], 20, 385);
  if (port == null) return;
  if (cmd != null && millis() - lastSend >= 100) { port.write(cmd + "\n"); lastSend = millis(); }
  if (cmd == null && wasHeld) port.write("S\n");
  wasHeld = cmd != null;
}

boolean button(int x, int y, String label) {
  boolean over = mouseX > x && mouseX < x + 110 && mouseY > y && mouseY < y + 36;
  boolean held = over && mousePressed && focused;
  fill(held ? color(0, 170, 120) : color(over ? 90 : 65));
  rect(x, y, 110, 36, 6);
  fill(255); textAlign(CENTER, CENTER);
  text(label, x + 55, y + 16);
  return held;
}

void serialEvent(Serial p) {
  String line = p.readStringUntil('\n');
  if (line == null) return;
  String[] parts = split(trim(line), ',');
  if (parts.length == 8 && parts[0].equals("D")) values = subset(parts, 1);
}
