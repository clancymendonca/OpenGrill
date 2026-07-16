#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// -------------------------
// OLED Configuration
// -------------------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// -------------------------
// DS18B20 Configuration
// -------------------------
#define ONE_WIRE_BUS 4

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// -------------------------
// Variables
// -------------------------
float grillTemp = 0.0;

void setup() {

  Serial.begin(115200);

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }

  display.clearDisplay();
  display.display();

  // Initialize Temperature Sensor
  sensors.begin();

  // Splash Screen
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 5);
  display.println("SMART");

  display.setCursor(25, 28);
  display.println("BBQ");

  display.display();

  delay(2000);
}

void loop() {

  // Read Temperature
  sensors.requestTemperatures();
  grillTemp = sensors.getTempCByIndex(0);

  // Serial Output
  Serial.print("Temperature: ");
  Serial.print(grillTemp);
  Serial.println(" C");

  // OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("SMART BBQ");

  display.drawLine(0,10,128,10,SSD1306_WHITE);

  display.setCursor(0,18);
  display.println("Grill Temp");

  display.setTextSize(2);
  display.setCursor(18,34);

  if (grillTemp == DEVICE_DISCONNECTED_C) {
    display.println("ERROR");
  } else {
    display.print(grillTemp,1);
    display.print((char)247);   // Degree symbol
    display.print("C");
  }

  display.display();

  delay(1000);
}