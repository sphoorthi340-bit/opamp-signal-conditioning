#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// LM35 Sensor Pin
const int lm35Pin = 35; 

void setup() {
  Serial.begin(115200);

  // Initialize the OLED display (Address 0x3C for 128x64)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Loop forever if screen fails
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // 1. Read the raw analog value (ESP32 ADC is 12-bit: 0 to 4095)
  int analogValue = analogRead(lm35Pin);
  
  // 2. Convert the raw value to voltage (ESP32 logic level is 3.3V)
  float sensorVoltage = analogValue * (3.3 / 4095.0);
  
  // 3. Apply the custom hardware calibration multiplier
  float temperatureC = sensorVoltage * 82.0;

  // 4. Draw to the OLED
  display.clearDisplay();
  
  // Top Title
  display.setTextSize(1);
  display.setCursor(12, 5);
  display.print("SMART THERMOSTAT");
  
  // Main Temperature Display
  display.setTextSize(3); 
  display.setCursor(20, 25);
  display.print(temperatureC, 1); // 1 decimal place for that 30.1C look
  display.print("C");
  
  display.display(); // Push the graphics to the screen
  
  // Wait 1 second before the next reading
  delay(1000); 
}