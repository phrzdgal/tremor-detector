/* 
tremor_accel_v01
*/
#include <Wire.h>

unsigned long lastSample = 0;
const int SAMPLE_INTERVAL = 10;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Waking the chip
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);  // PWR_MGMT_1 register
  Wire.write(0);     // value 0 = wake up
  Wire.endTransmission();
}

void loop() {
  // Sampling done at 20Hz -- 10ms between samples taken.
  if (millis() - lastSample >= SAMPLE_INTERVAL)
  {
    lastSample += SAMPLE_INTERVAL;
    // Burst-reading acceleration
    Wire.beginTransmission(0x68);
    Wire.write(0x3B);
    Wire.endTransmission(false);  // false = no stop bit, keep the bus for the read
    Wire.requestFrom(0x68, 6);

    int16_t rawX = (Wire.read() << 8) | Wire.read();
    float convertedDataX = rawX / 16384.0;  // 16384.0 = sensitivity scale factor = 1g
    int16_t rawY = (Wire.read() << 8) | Wire.read();
    float convertedDataY = rawY / 16384.0;
    int16_t rawZ = (Wire.read() << 8) | Wire.read();
    float convertedDataZ = rawZ / 16384.0;

    Serial.print(millis());
    Serial.print(", ");
    Serial.print(convertedDataX);
    Serial.print(", ");
    Serial.print(convertedDataY);
    Serial.print(", ");
    Serial.println(convertedDataZ);
  }
}
