#include <Servo.h>

// ----- Matrix pins -----
const byte ROW_PIN[8] = {2, 3, 4, 5, A3, A2, A1, A0};
const byte COL_PIN[8] = {6, 7, 8, 9, 10, 11, 12, 13};

// ----- State -----
Servo myservo;
byte frame[8];          // frame[col] = bitmask of lit rows (bit 0 = row 0 = farthest)
long cm = 0;            // latest distance received (0-144)
bool haveReading = false;
String inBuf = "";
int lastCol = -1;

// Read distance from Serial without blocking
void readSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (inBuf.length() > 0) {
        cm = constrain(inBuf.toInt(), 0, 144);
        haveReading = true;
        Serial.println(cm);
        inBuf = "";
      }
    } else {
      inBuf += c;
    }
  }
}

void plotPoint(int angle, long dist) {
  int col = 7 - constrain(angle / 22, 0, 7);   // flipped: angle 0 now lands on the last column
  int band = constrain(dist / 5, 0, 7);
  int row = 7 - band;

  if (col != lastCol) {
    frame[col] = 0;
    lastCol = col;
  }
  frame[col] |= (1 << row);
}

// Multiplex the whole frame for 'ms' milliseconds
void refreshDisplay(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    for (byte c = 0; c < 8; c++) {
      for (byte r = 0; r < 8; r++) {
        digitalWrite(ROW_PIN[r], (frame[c] >> r) & 1);
      }
      digitalWrite(COL_PIN[c], LOW);       // columns are active LOW
      delayMicroseconds(1000);
      digitalWrite(COL_PIN[c], HIGH);
    }
  }
}

void sweepStep(int angle) {
  myservo.write(angle);
  readSerial();
  if (haveReading) plotPoint(angle, cm);
  refreshDisplay(10);                      // also acts as the servo settle delay
}

void setup() {
  Serial.begin(9600);
  myservo.attach(A5);
  for (byte i = 0; i < 8; i++) {
    pinMode(ROW_PIN[i], OUTPUT);
    pinMode(COL_PIN[i], OUTPUT);
    digitalWrite(ROW_PIN[i], LOW);
    digitalWrite(COL_PIN[i], HIGH);
    frame[i] = 0;
  }
}

void loop() {
  for (int angle = 0; angle <= 176; angle++)  sweepStep(angle);
  for (int angle = 176; angle >= 0; angle--)  sweepStep(angle);
}