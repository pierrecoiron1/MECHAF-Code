#include <Arduino.h>
#include <SCSCL.h>

#define S_RXD 18
#define S_TXD 19

#define SERVO_ID 1
#define SPEED    300   // 0-1000
#define MOVE_MS  1000  // time (ms) to complete each move

SCSCL st(0); // End=0: little-endian byte order

void flushRx() {
  delay(10);
  while (Serial1.available()) Serial1.read();
}

void moveTo(int pos) {
  flushRx();
  st.WritePos(SERVO_ID, pos, MOVE_MS, SPEED);
  Serial.print("Moving to: ");
  Serial.println(pos);
}

int readPos() {
  flushRx();
  return st.ReadPos(SERVO_ID);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(1000000, SERIAL_8N1, S_RXD, S_TXD);
  st.pSerial = &Serial1;
  Serial.println("Servo online.");
}

void loop() {
  Serial.println(">> moving to 0");
  moveTo(0);
  delay(2000);
  Serial.print("Position: "); Serial.println(readPos());

  Serial.println(">> moving to 512");
  moveTo(512);
  delay(2000);
  Serial.print("Position: "); Serial.println(readPos());

  Serial.println(">> moving to 1023");
  moveTo(1023);
  delay(2000);
  Serial.print("Position: "); Serial.println(readPos());

  Serial.println(">> moving to 512");
  moveTo(512);
  delay(2000);
  Serial.print("Position: "); Serial.println(readPos());
}
