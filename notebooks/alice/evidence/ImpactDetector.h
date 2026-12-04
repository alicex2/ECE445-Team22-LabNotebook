#pragma once
#include <stdint.h>
#include "Config.h"

// Pure sample-domain detector, shared with host-side regression tests.
class ImpactDetector {
public:
  bool ready=false, calibrating=true;
  uint16_t baseline=0, raw=0, noisePeak=0, threshold=Config::INITIAL_HIT_THRESHOLD;
  uint16_t calMin=4095, calMax=0, lastDelta=0;
  uint32_t samples=0, detections=0;
  void calibrate() {
    ready=false; calibrating=true; calN=0; sum=0; calMin=4095; calMax=0;
    above=0; quiet=0; latched=false; noisePeak=0;
  }
  bool feed(uint16_t value) {
    raw=value; ++samples;
    if (calibrating) {
      sum+=value; ++calN;
      if(value<calMin) calMin=value;
      if(value>calMax) calMax=value;
      if(calN>=Config::ADC_SAMPLE_HZ*Config::CALIBRATION_MS/1000) {
        baseline=static_cast<uint16_t>((sum+calN/2)/calN);
        uint16_t a=baseline-calMin, b=calMax-baseline;
        noisePeak=a>b?a:b;
        ready=baseline>200 && baseline<3800 && calMin>32 && calMax<4060 && noisePeak<threshold/2;
        baselineQ16=int32_t(baseline)<<16;
        calibrating=false;
      }
      return false;
    }
    if(!ready) return false;
    int delta=int(value)-int(baseline);
    uint16_t magnitude=static_cast<uint16_t>(delta<0?-delta:delta);
    if(magnitude<threshold/2) { if(quiet<0xFFFFFFFFUL) ++quiet; }
    else quiet=0;
    constexpr uint32_t lockSamples=Config::ADC_SAMPLE_HZ*Config::HIT_LOCKOUT_MS/1000;
    constexpr uint32_t quietSamples=Config::ADC_SAMPLE_HZ*Config::QUIET_REARM_MS/1000;
    if(latched && uint32_t(samples-lastHit)>=lockSamples && quiet>=quietSamples) latched=false;
    if(!latched && magnitude>=threshold) {
      if(++above>=2) { // Two consecutive samples: 100 us at 20 ksps.
        lastHit=samples; latched=true; above=0; lastDelta=magnitude; ++detections;
        return true;
      }
    } else above=0;
    // Slow baseline tracking only while quiet, never through a detected impact.
    if(!latched && quiet>=quietSamples && magnitude<threshold/4) {
      baselineQ16+=((int32_t(value)<<16)-baselineQ16)/65536;
      baseline=static_cast<uint16_t>(baselineQ16>>16);
    }
    return false;
  }
private:
  uint64_t sum=0;
  uint32_t calN=0, lastHit=0, quiet=0;
  int32_t baselineQ16=0;
  uint8_t above=0;
  bool latched=false;
};
