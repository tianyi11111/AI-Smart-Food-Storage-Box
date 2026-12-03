#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <OneWire.h>
#include <DallasTemperature.h>

Adafruit_BMP280 bmp;
OneWire oneWire(4);
DallasTemperature thermometer(&oneWire);

bool bmpReady = false;
unsigned long lastBmpCheck = 0;

bool initBmp() {
  for (uint8_t address = 0x76; address <= 0x77; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() != 0) {
      continue;
    }

    Serial0.print("I2C device found at 0x");
    Serial0.println(address, HEX);
    if (bmp.begin(address)) {
      Serial0.print("BMP280 ready at 0x");
      Serial0.println(address, HEX);
      return true;
    }
    Serial0.println("I2C device is not recognized as BMP280");
  }
  int found = 0;
  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial0.print("I2C scan found 0x");
      Serial0.println(address, HEX);
      ++found;
    }
  }
  if (found == 0) Serial0.println("I2C scan: no devices detected");
  Serial0.println("BMP280 unavailable: check module power, type, and I2C bus");
  return false;
}

const int RED_PIN = 5;
const int YELLOW_PIN = 6;
const int GREEN_PIN = 7;

// r红灯、y黄灯、g绿灯、o全灭
void setLight(char command) {
  digitalWrite(RED_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);

  if (command == 'r') {
    digitalWrite(RED_PIN, HIGH);
  } else if (command == 'y') {
    digitalWrite(YELLOW_PIN, HIGH);
  } else if (command == 'g') {
    digitalWrite(GREEN_PIN, HIGH);
  }

  Serial0.print("Light command: ");
  Serial0.println(command);
}

void setup() {
  Serial0.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, 18, 17);

  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  setLight('o');

  Wire.begin(8, 9);
  bmpReady = initBmp();
  lastBmpCheck = millis();

  thermometer.begin();
  thermometer.setWaitForConversion(true);
  thermometer.setResolution(12);

  delay(1000);
  Serial0.println("BOX sender + LED started");
  Serial0.println("Send: r / y / g / o");
}

void loop() {
  if (!bmpReady && millis() - lastBmpCheck >= 10000) {
    bmpReady = initBmp();
    lastBmpCheck = millis();
  }
  // 处理电脑发来的灯光指令
  while (Serial0.available()) {
    char command = Serial0.read();

    if (command == 'r' || command == 'y' ||
        command == 'g' || command == 'o') {
      setLight(command);
    }
  }

  // 读取温度
  thermometer.requestTemperatures();
  float temperature = thermometer.getTempCByIndex(0);
  Serial0.print("DS count = ");
Serial0.println(thermometer.getDeviceCount());
Serial0.print("DS raw C = ");
Serial0.println(temperature);

  String message = "BOX,Temperature=";

  if (temperature == DEVICE_DISCONNECTED_C) {
    message += "NA";
  } else {
    message += String(temperature, 2);
  }

  // 读取气压
  message += " C,Pressure=";

  if (bmpReady) {
    message += String(bmp.readPressure() / 1000.0, 2);
  } else {
    message += "NA";
  }

  message += " kPa";

  // 发给底座，同时显示在电脑上
  Serial1.println(message);
  Serial0.println(message);

  // 显示底座回复
static String baseLine = "";

while (Serial1.available()) {
  char c = Serial1.read();

  if (c == '\n') {
    baseLine.trim();

    if (baseLine.startsWith("LED:") && baseLine.length() == 5) {
      setLight(baseLine.charAt(4));
    } else if (baseLine.length() > 0) {
      Serial0.println(baseLine);
    }

    baseLine = "";
  } else if (baseLine.length() < 40) {
    baseLine += c;
  } else {
    baseLine = "";
  }
}
delay(1000);
}
