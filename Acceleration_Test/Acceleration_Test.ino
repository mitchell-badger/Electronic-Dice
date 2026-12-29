
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

// &Wire = Address of Wire
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// MPU6050 configuration
#define MPU6050_ADDR 0x68 // I2C address of sensor
#define PWR_MGMT1 0x6B // Power Register
#define ACCEL_X1OUT 0x3B // First Data OUT Register

// 0x3B X1
// 0x3C X0
// 0x3D Y1
// 0x3E Y0
// 0x3F Z1
// 0x40 Z0

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Initialize MPU6050
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(PWR_MGMT1); // Point I2C to PWR_MGMT
  Wire.write(0x00); // Wake up sensor
  Wire.endTransmission();

  // Initialize OLED
  if (!display.begin(OLED_ADDR, true)) {
    Serial.println("OLED initialization failed!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(1);
  display.setCursor(20, 25);
  display.println("Accelerometer");
  display.display();

  delay(1000);
}

void loop() {
  int16_t accelX, accelY, accelZ;

  // Select starting register
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(ACCEL_X1OUT); // Point I2C to ACCEL_X1OUT
  Wire.endTransmission(false);

  // Request 6 bytes (2 per axis)
  Wire.requestFrom(MPU6050_ADDR, 6, true);

  if (Wire.available() < 6) {
    Serial.println("MPU6050 read failed!");
    return;
  }

  // High Byte shifted 8 | Low Byte
  accelX = (int16_t)((Wire.read() << 8) | Wire.read());
  accelY = (int16_t)((Wire.read() << 8) | Wire.read());
  accelZ = (int16_t)((Wire.read() << 8) | Wire.read());

  // Convert raw values into g
  // Default MPU6050 range: +/- 2g
  float x = accelX / 16384.0;
  float y = accelY / 16384.0;
  float z = accelZ / 16384.0;

  float total = sqrt(x*x + y*y + z*z);



  // OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ACCELERATION (g)");

  display.drawLine(0, 11, 127, 11, SH110X_WHITE);

  display.setCursor(0, 17);
  display.print("X: ");
  display.println(x, 3);

  display.setCursor(0, 28);
  display.print("Y: ");
  display.println(y, 3);

  display.setCursor(0, 39);
  display.print("Z: ");
  display.println(z, 3);

  display.drawLine(0, 51, 127, 51, SH110X_WHITE);

  display.setCursor(0, 54);
  display.print("Total: ");
  display.print(total, 3);
  display.print(" g");

  display.display();

  delay(100);
}
