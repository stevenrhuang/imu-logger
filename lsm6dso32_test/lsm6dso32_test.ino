#include <Wire.h>

const int SENS = 0x6A;
float ax, ay, az;
uint8_t axh, axl, ayh, ayl, azh, azl;
int16_t axRaw, ayRaw, azRaw;

uint8_t status;

int sampleCount = 0;
int lastSample = 0;

float magnitude;

void setup() {
  Serial.begin(115200);
  while (!Serial)
    delay(10);
  Wire.begin();
  Wire.setClock(400000);

  Wire.beginTransmission(SENS);
  Wire.write(0x10);
  Wire.write(0x74);
  Wire.endTransmission(true);

  Wire.beginTransmission(SENS);
  Wire.write(0x18);
  Wire.write(0xE2);
  Wire.endTransmission(true);

  Wire.beginTransmission(SENS);
  Wire.write(0x0F);
  Wire.endTransmission(false);
  Wire.requestFrom(SENS, 1, true);

  Serial.println(Wire.read());

  Wire.beginTransmission(SENS);
  Wire.write(0x10);
  Wire.endTransmission(false);
  Wire.requestFrom(SENS, 1, true);

  Serial.println(Wire.read());

  Wire.beginTransmission(SENS);
  Wire.write(0x18);
  Wire.endTransmission(false);
  Wire.requestFrom(SENS, 1, true);

  Serial.println(Wire.read());

}

void loop() {

  Wire.beginTransmission(SENS);
  Wire.write(0x1E);
  Wire.endTransmission(false);
  Wire.requestFrom(SENS, 1, true);
  status = Wire.read();

  if ((status & 0b00000001) == 0b00000001) {
    sampleCount += 1;

    // Read acceleromter data
    Wire.beginTransmission(SENS);
    Wire.write(0x28);  // Start with register 0x28 (OUTX_L_A)
    Wire.endTransmission(false);
    Wire.requestFrom(SENS, 6, true);  // Read 6 registers total, each axis value is stored in 2 registers

    axl = Wire.read();
    axh = Wire.read();
    ayl = Wire.read();
    ayh = Wire.read();
    azl = Wire.read();
    azh = Wire.read();

    axRaw = axh << 8 | axl;
    ayRaw = ayh << 8 | ayl;
    azRaw = azh << 8 | azl;

    //For a range of +-32g, we need to divide the raw values by (1000/0.976), per the datasheet
    ax = axRaw / (1000/0.976);  // X-axis value
    ay = ayRaw / (1000/0.976);  // Y-axis value
    az = azRaw / (1000/0.976);  // Z-axis value

  }

  if (millis() - lastSample >= 1000) {
    lastSample = millis();
    Serial.println(sampleCount);
    sampleCount = 0;
  }

  magnitude = sqrt(ax * ax + ay * ay + az * az);

  // Serial.print(ax);
  // Serial.print(",");
  // Serial.print(ay);
  // Serial.print(",");
  // Serial.print(az);
  // Serial.print(",");
  // Serial.println(magnitude, 5);

}
