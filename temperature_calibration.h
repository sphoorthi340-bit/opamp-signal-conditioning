#pragma once

#include <cmath>

struct TemperatureCalibration {
  float millivoltsAtZeroC;
  float millivoltsPerDegreeC;
};

constexpr float MIN_ADC_MILLIVOLTS = 150.0f;
constexpr float MAX_ADC_MILLIVOLTS = 3100.0f;

// Preserve the multiplier used by the original sketch as an initial estimate.
constexpr TemperatureCalibration CALIBRATION = {0.0f, 1000.0f / 82.0f};

inline bool calculateTemperature(float millivolts, const TemperatureCalibration& calibration,
                                 float& temperatureC) {
  if (!std::isfinite(millivolts) ||
      millivolts < MIN_ADC_MILLIVOLTS || millivolts > MAX_ADC_MILLIVOLTS ||
      !std::isfinite(calibration.millivoltsAtZeroC) ||
      !std::isfinite(calibration.millivoltsPerDegreeC) || calibration.millivoltsPerDegreeC <= 0) {
    return false;
  }
  const float corrected = (millivolts - calibration.millivoltsAtZeroC) /
                          calibration.millivoltsPerDegreeC;
  if (!std::isfinite(corrected)) return false;
  temperatureC = corrected;
  return true;
}
