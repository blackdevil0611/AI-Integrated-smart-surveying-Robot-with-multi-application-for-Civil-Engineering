#include <Wire.h>
#include <MPU6050_tockn.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
MPU6050 mpu6050(Wire);

float x, y, z;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Level");

  Wire.begin(21, 22);

  mpu6050.begin();

  Serial.println("Keep sensor still...");
  delay(2000);
  mpu6050.calcGyroOffsets(true);
}

void loop() {
  mpu6050.update();

  // Get raw acceleration values
  x = mpu6050.getAccX();
  y = mpu6050.getAccY();
  z = mpu6050.getAccZ();

  // Send data
  SerialBT.print("X: ");
  SerialBT.print(x, 2);
  SerialBT.print(" Y: ");
  SerialBT.print(y, 2);
  SerialBT.print(" Z: ");
  SerialBT.print(z, 2);

  // 🔥 LEVEL CONDITION
  // When flat: X ≈ 0, Y ≈ 0, Z ≈ 1
  if (abs(x) < 0.1 && abs(y) < 0.1 && z > 0.9) {
    SerialBT.println("  --> LEVEL ✅");
  } else {
    SerialBT.println("  --> NOT LEVEL ❌");
  }

  delay(200);
}