#include <Wire.h>
#include <SPI.h>
#include "SdFat.h"

#define SD_CS_PIN 23

SdFat SD;
FsFile myFile;
SdSpiConfig config(SD_CS_PIN, DEDICATED_SPI, SD_SCK_MHZ(16), &SPI1);

const int SENS = 0x6A;
float ax, ay, az;
uint8_t axh, axl, ayh, ayl, azh, azl;
int16_t axRaw, ayRaw, azRaw;

uint8_t status;

bool lightMode = false;
int sampleCount = 0;
unsigned long lastSample;

float magnitude;

void setup() {
  // Open serial communications and wait for port to open:
  Serial.begin(115200);
  delay(100);  // RP2040 delay is not a bad idea

  pinMode(SCL, OUTPUT);
  pinMode(SDA, INPUT);
  for (int i = 0; i < 20; i++) {
    digitalWrite(SCL, LOW);
    delayMicroseconds(5);
    digitalWrite(SCL, HIGH);
    delayMicroseconds(5);
    if (digitalRead(SDA) == HIGH) {
      break;
    }
  }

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

  Serial.print("Initializing SD card...");

  // Retry mechanism for SD card initialization
  while (!SD.begin(config)) {
    Serial.println("initialization failed! Retrying...");
    delay(1000); // Wait for a second before retrying
  }
  Serial.println("initialization done.");

  int fileNumber = 1;
  char fileName[20];
  sprintf(fileName, "run%03d.csv", fileNumber);

  while (SD.exists(fileName)) {
    fileNumber +=  1;
    sprintf(fileName, "run%03d.csv", fileNumber);
  }

  // open the file. note that only one file can be open at a time,
  // so you have to close this one before opening another.
  myFile = SD.open(fileName, FILE_WRITE);

  pinMode(LED_BUILTIN, OUTPUT);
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

    myFile.print(micros());
    myFile.print(",");
    myFile.print(ax, 3);
    myFile.print(",");
    myFile.print(ay, 3);
    myFile.print(",");
    myFile.println(az, 3);
  }

  if (millis() - lastSample >= 1000) {
    lastSample = millis();
    Serial.println(sampleCount);
    sampleCount = 0;
    myFile.flush();
    if (lightMode != true) {
      digitalWrite(LED_BUILTIN, HIGH);
      lightMode = true;
    } else {
      digitalWrite(LED_BUILTIN, LOW);
      lightMode = false;
    }
    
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
