#include "temperature_calibration.h"

#include <cassert>
#include <limits>

int main() {
  float celsius = 0;
  assert(calculateTemperature(300.0f, CALIBRATION, celsius));
  assert(std::abs(celsius - 24.6f) < 0.01f);

  const TemperatureCalibration calibrated = {100.0f, 20.0f};
  assert(calculateTemperature(600.0f, calibrated, celsius));
  assert(std::abs(celsius - 25.0f) < 0.01f);

  assert(calculateTemperature(MIN_ADC_MILLIVOLTS, calibrated, celsius));
  assert(calculateTemperature(MAX_ADC_MILLIVOLTS, calibrated, celsius));
  assert(!calculateTemperature(149.0f, calibrated, celsius));
  assert(!calculateTemperature(3101.0f, calibrated, celsius));
  assert(!calculateTemperature(std::numeric_limits<float>::quiet_NaN(), calibrated, celsius));
  assert(!calculateTemperature(600.0f, {0.0f, 0.0f}, celsius));
}
