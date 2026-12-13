#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include "temperature_calibration.h"

constexpr int SENSOR_PIN = 35;
constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr int SAMPLE_COUNT = 8;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool displayReady = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSOR_PIN, ADC_11db);
  Wire.begin(21, 22);
  Wire.beginTransmission(OLED_ADDRESS);
  displayReady = Wire.endTransmission() == 0 &&
                 display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS, true, false);
  if (!displayReady) {
    Serial.println("OLED unavailable. Measurements continue over serial.");
  }
}

void loop() {
  uint32_t totalMillivolts = 0;
  bool withinRange = true;
  for (int i = 0; i < SAMPLE_COUNT; ++i) {
    const uint32_t sample = analogReadMilliVolts(SENSOR_PIN);
    totalMillivolts += sample;
    withinRange &= sample >= MIN_ADC_MILLIVOLTS && sample <= MAX_ADC_MILLIVOLTS;
    delay(4);
  }
  const float millivolts = static_cast<float>(totalMillivolts) / SAMPLE_COUNT;
  float temperatureC = 0;
  const bool valid = withinRange && calculateTemperature(millivolts, CALIBRATION, temperatureC);
  if (valid) {
    Serial.printf("adc_mv=%.1f temperature_c=%.1f\n", millivolts, temperatureC);
  } else {
    Serial.printf("adc_mv=%.1f temperature_unavailable\n", millivolts);
  }

  if (displayReady) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 5);
    display.print("LM35 Temperature");
    display.setCursor(0, 25);
    if (valid) {
      display.setTextSize(3);
      display.printf("%.1f C", temperatureC);
    } else {
      display.println("Reading unavailable");
    }
    display.setTextSize(1);
    display.setCursor(0, 55);
    display.printf("ADC %.1f mV", millivolts);
    display.display();
  }
  delay(1000);
}
