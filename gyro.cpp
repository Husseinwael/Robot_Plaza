#include "gyro.h"

float gyroZ_offset = 0;

void Gyro_Init() {
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  Wire.beginTransmission(MPU);
  Wire.write(0x1B);
  Wire.write(0x00);
  Wire.endTransmission(true);
}

void Calibrate_Gyro() {
  float total = 0;
  for (int i = 0; i < 500; i++) {
    total += Read_GyroZ();
    delay(2);
  }
  gyroZ_offset = total / 500.0;
}

float Read_GyroZ() {
  Wire.beginTransmission(MPU);
  Wire.write(0x47);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU, (uint8_t)2, (uint8_t)true);

  int16_t raw = (Wire.read() << 8) | Wire.read();

  // Conversion factor preserved from the tested original firmware.
  return raw / 73.5;
}
