/* 
tremor_accel_v01
*/
#include <Wire.h>

unsigned long lastSample = 0;
const int SAMPLE_INTERVAL = 10;

float offsetX = 0, offsetY = 0, offsetZ = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Waking the chip
  Wire.beginTransmission(0x68);  // "I want to talk to you."
  Wire.write(0x6B);  // PWR_MGMT_1 register - "I want to interact at register 0x6B."
  Wire.write(0);     // value 0 means "everything off, including sleep/standby which gets 0 or off."
  Wire.endTransmission();

  // Initial data calibration
  long sumX = 0, sumY = 0, sumZ = 0;

  for (int i = 0; i < 100; i++)
  {
    Wire.beginTransmission(0x68);
    Wire.write(0x3B);  // 0x3B is first of six consecutive acceleration registers. 
    Wire.endTransmission(false);  // "Send this, but don't fuly close the bus connection yet (code below)."
    Wire.requestFrom(0x68, 6);

    int16_t rawX = (Wire.read() << 8) | Wire.read();
    int16_t rawY = (Wire.read() << 8) | Wire.read();
    int16_t rawZ = (Wire.read() << 8) | Wire.read();

    sumX += rawX;
    sumY += rawY;
    sumZ += rawZ;

    delay(10);  // ~100Hz during calibration too
  }

  // Offsets are constant, unchanging errors present in each reading, every time.
  offsetX = (sumX / 100.0) / 16384.0;
  offsetY = (sumY / 100.0) / 16384.0;
  offsetZ = (sumZ / 100.0) / 16384.0 - 1.0;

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

    convertedDataX -= offsetX;
    convertedDataY -= offsetY;
    convertedDataZ -= offsetX;

    Serial.print(millis());
    Serial.print(", ");
    Serial.print(convertedDataX);
    Serial.print(", ");
    Serial.print(convertedDataY);
    Serial.print(", ");
    Serial.println(convertedDataZ);
  }
}
