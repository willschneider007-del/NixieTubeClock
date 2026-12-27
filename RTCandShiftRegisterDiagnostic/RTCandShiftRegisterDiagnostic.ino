#include <Wire.h>
#include <DS3231.h>

const int ser = 7, srclk = 8, rclk = 9;
DS3231 myRTC;
bool h12, hPM;

void writeRegisters(uint16_t v) {
  digitalWrite(rclk, LOW);
  shiftOut(ser, srclk, MSBFIRST, highByte(v));  // chip 2
  shiftOut(ser, srclk, MSBFIRST, lowByte(v));   // chip 1
  digitalWrite(rclk, HIGH);
}

void setup() {
  pinMode(ser, OUTPUT);
  pinMode(srclk, OUTPUT);
  pinMode(rclk, OUTPUT);

  Serial.begin(9600);
  while (!Serial && millis() < 5000);  // wait for Serial Monitor to open
  Wire.begin();

  Serial.println("I2C scan:");
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("  found 0x");
      Serial.println(addr, HEX);
    }
  }
  Serial.println("scan done");
}

void loop() {
  for (int i = 0; i < 16; i++) {
    writeRegisters(1u << i);
    Serial.print("Bit ");
    Serial.print(i);
    Serial.print("   RTC ");
    Serial.print(myRTC.getHour(h12, hPM));
    Serial.print(':');
    Serial.print(myRTC.getMinute());
    Serial.print(':');
    Serial.println(myRTC.getSecond());
    delay(1000);
  }
}