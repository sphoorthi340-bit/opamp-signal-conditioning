# LM35 temperature measurement with op-amp signal conditioning

Repository owner: [S Shashank Sphoorthi](https://github.com/sphoorthi340-bit).

This prototype conditions the output of an LM35 sensor with an LM358 non-inverting amplifier and an RC low-pass filter. An ESP32 reads the conditioned voltage, applies a temperature calibration, and reports to an OLED and the serial monitor.

![Original breadboard prototype](assets/setup_3.jpg)

```mermaid
flowchart LR
    LM35[LM35 sensor] --> Amp[LM358 non-inverting amplifier]
    Amp --> RC[RC low-pass filter]
    RC --> ADC[ESP32 ADC with calibrated millivolt conversion]
    ADC --> Output[Serial output and OLED]
```

## Wire and build

| Signal | Connection |
| --- | --- |
| Conditioned analog voltage | GPIO 35, ADC1 |
| OLED SDA and SCL | GPIO 21 and GPIO 22 |
| OLED address | `0x3C` |
| Reference ground | Common ground between the sensor, amplifier, and ESP32 |

The LM35 nominal sensitivity is 10 mV/°C. In the non-inverting stage, gain is `1 + Rf/Rg`, where `Rf` connects output to the inverting input and `Rg` connects that input to the reference. Measure the full conditioned voltage range before wiring GPIO 35. Use suitable attenuation or change the gain if the circuit can exceed the ESP32 input limits. A simulated 5 V output must never be wired directly to an ESP32 ADC input. See the [ESP32 ADC API and measurable ranges](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html).

Use ESP32 core 3.3.12 with Adafruit SSD1306 2.5.17, Adafruit GFX 1.13.0, and Adafruit BusIO 1.17.4. Open the sketch in a directory named `opamp-signal-conditioning` beside `temperature_calibration.h`. For the DOIT ESP32 DevKit V1, compile with:

```sh
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 opamp-signal-conditioning
```

Open the serial monitor at 115200 baud. The sketch averages eight calibrated ADC readings. It reports the input millivolts and omits the temperature if any sample falls outside the configured ESP32 ADC measurement range. Serial reporting continues without an OLED.

## Calibrate and validate

1. Use a reference thermometer at two steady temperatures and record the conditioned ADC input in millivolts at each point.
2. Calculate the slope as `(V2 - V1) / (T2 - T1)` in mV/°C. Calculate the zero-degree intercept as `V1 - slope * T1`.
3. Enter the intercept and slope in [the calibration header](temperature_calibration.h). Verify at one or more temperatures that were not used to fit the constants.

The checked-in slope carries forward the earlier firmware's nominal multiplier as a starting estimate. The lab report's approximately 5 V/V result is from a simulation sweep. Calibration of the assembled circuit, ADC accuracy, and residual error still require bench measurements. [Original lab report](cbp06%20%281%29.pdf)

Run the host conversion checks from the repository root:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -I. tests/temperature_calibration_test.cpp -o /tmp/temperature_calibration_test
/tmp/temperature_calibration_test
```

[MIT license](LICENSE)
