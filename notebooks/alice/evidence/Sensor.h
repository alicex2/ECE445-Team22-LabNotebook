#pragma once
#include <stdint.h>
struct SensorEvent {
  uint32_t epoch, trial, stampUs;
  uint16_t delta;
  bool armed;
};
struct SensorStatus {
  bool running=false, ready=false, calibrating=true;
  uint16_t raw=0, baseline=0, noise=0, threshold=200, minimum=4095, maximum=0;
  uint32_t samples=0, detections=0, overflows=0, dropped=0, calibration=0;
};
bool sensorBegin();
SensorStatus sensorStatus();
void sensorCalibrate(uint16_t threshold=0);
void sensorArm(bool enabled, uint32_t epoch, uint32_t trial);
bool sensorPop(SensorEvent &event);
