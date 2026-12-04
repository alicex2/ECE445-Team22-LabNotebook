#include <Arduino.h>
#include "esp_adc/adc_continuous.h"
#include "soc/soc_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "Sensor.h"
#include "ImpactDetector.h"
#include "Debug.h"

namespace {
adc_continuous_handle_t adc=nullptr;
QueueHandle_t events=nullptr;
portMUX_TYPE guard=portMUX_INITIALIZER_UNLOCKED;
struct Controls {
  bool armed=false;
  uint32_t epoch=0, trial=0, calibration=1;
  int64_t armedAtUs=0;
  uint16_t threshold=Config::INITIAL_HIT_THRESHOLD;
} controls;
SensorStatus status;
uint32_t overflowCount=0;
bool IRAM_ATTR overflowCallback(adc_continuous_handle_t, const adc_continuous_evt_data_t*, void*) {
  portENTER_CRITICAL_ISR(&guard); ++overflowCount; portEXIT_CRITICAL_ISR(&guard);
  return false;
}
void acquisition(void*) {
  ImpactDetector detector;
  uint32_t lastCalibration=0, dropped=0, lastOverflow=0;
  uint8_t buffer[256] __attribute__((aligned(4)));
  for(;;) {
    Controls c;
    portENTER_CRITICAL(&guard); c=controls; portEXIT_CRITICAL(&guard);
    if(c.calibration!=lastCalibration) {
      detector.threshold=c.threshold; detector.calibrate(); lastCalibration=c.calibration;
    }
    uint32_t bytes=0;
    esp_err_t result=adc_continuous_read(adc,buffer,sizeof(buffer),&bytes,30);
    int64_t endUs=esp_timer_get_time();
    uint32_t currentOverflow;
    portENTER_CRITICAL(&guard); currentOverflow=overflowCount; portEXIT_CRITICAL(&guard);
    if((result!=ESP_OK && result!=ESP_ERR_TIMEOUT) || currentOverflow!=lastOverflow) {
      // A data discontinuity invalidates the current calibration. Fail closed;
      // the controller must stop and the user can request calibration again.
      detector.ready=false; detector.calibrating=false;
    }
    lastOverflow=currentOverflow;
    if(result==ESP_OK) {
      for(uint32_t i=0;i+SOC_ADC_DIGI_RESULT_BYTES<=bytes;i+=SOC_ADC_DIGI_RESULT_BYTES) {
        const auto *sample=reinterpret_cast<const adc_digi_output_data_t*>(buffer+i);
        if(sample->type2.channel!=ADC_CHANNEL_0 || sample->type2.unit!=0) continue;
        uint32_t trailing=(bytes-i-SOC_ADC_DIGI_RESULT_BYTES)/SOC_ADC_DIGI_RESULT_BYTES;
        // Estimated sample timestamp, derived from frame read completion.
        // This is NOT a synchronized controller/target latency measurement.
        int64_t sampleUs=endUs-trailing*(1000000UL/Config::ADC_SAMPLE_HZ);
        if(detector.feed(sample->type2.data)) {
          debugMark();
          bool armed=c.armed && sampleUs>=c.armedAtUs;
          SensorEvent event{c.epoch,c.trial,static_cast<uint32_t>(sampleUs),detector.lastDelta,armed};
          if(xQueueSend(events,&event,0)!=pdTRUE) ++dropped;
        }
      }
    }
    portENTER_CRITICAL(&guard);
    status.running=true; status.ready=detector.ready; status.calibrating=detector.calibrating;
    status.raw=detector.raw; status.baseline=detector.baseline; status.noise=detector.noisePeak;
    status.threshold=detector.threshold; status.minimum=detector.calMin; status.maximum=detector.calMax;
    status.samples=detector.samples; status.detections=detector.detections; status.dropped=dropped;
    status.overflows=overflowCount; status.calibration=lastCalibration;
    portEXIT_CRITICAL(&guard);
  }
}
}
bool sensorBegin() {
  events=xQueueCreate(16,sizeof(SensorEvent));
  if(!events) return false;
  adc_continuous_handle_cfg_t handleConfig={};
  handleConfig.max_store_buf_size=4096;
  handleConfig.conv_frame_size=256;
  handleConfig.flags.flush_pool=1;
  esp_err_t err=adc_continuous_new_handle(&handleConfig,&adc);
  if(err!=ESP_OK) { Serial0.printf("ADC create error: %s\n",esp_err_to_name(err)); return false; }
  adc_digi_pattern_config_t pattern={};
  pattern.atten=ADC_ATTEN_DB_12;
  pattern.channel=ADC_CHANNEL_0;
  pattern.unit=ADC_UNIT_1;
  pattern.bit_width=SOC_ADC_DIGI_MAX_BITWIDTH;
  adc_continuous_config_t config={};
  config.sample_freq_hz=Config::ADC_SAMPLE_HZ;
  config.conv_mode=ADC_CONV_SINGLE_UNIT_1;
  config.format=ADC_DIGI_OUTPUT_FORMAT_TYPE2;
  config.pattern_num=1;
  config.adc_pattern=&pattern;
  err=adc_continuous_config(adc,&config);
  adc_continuous_evt_cbs_t callbacks={}; callbacks.on_pool_ovf=overflowCallback;
  if(err==ESP_OK) err=adc_continuous_register_event_callbacks(adc,&callbacks,nullptr);
  if(err==ESP_OK) err=adc_continuous_start(adc);
  if(err!=ESP_OK) { Serial0.printf("ADC start error: %s\n",esp_err_to_name(err)); return false; }
  if(xTaskCreatePinnedToCore(acquisition,"piezo_adc",4096,nullptr,3,nullptr,1)!=pdPASS) {
    adc_continuous_stop(adc); return false;
  }
  return true;
}
SensorStatus sensorStatus() {
  SensorStatus copy;
  portENTER_CRITICAL(&guard);
  copy=status;
  if(copy.calibration!=controls.calibration) { copy.ready=false; copy.calibrating=true; }
  portEXIT_CRITICAL(&guard);
  return copy;
}
void sensorCalibrate(uint16_t threshold) {
  portENTER_CRITICAL(&guard);
  controls.armed=false;
  if(threshold>=10 && threshold<=2000) controls.threshold=threshold;
  ++controls.calibration;
  // Publish not-ready immediately, before the acquisition task consumes request.
  status.ready=false; status.calibrating=true;
  portEXIT_CRITICAL(&guard);
}
void sensorArm(bool enabled, uint32_t epoch, uint32_t trial) {
  int64_t nowUs=esp_timer_get_time();
  portENTER_CRITICAL(&guard);
  if(enabled && (!controls.armed || controls.epoch!=epoch || controls.trial!=trial)) {
    controls.armedAtUs=nowUs;
  }
  controls.armed=enabled; controls.epoch=epoch; controls.trial=trial;
  portEXIT_CRITICAL(&guard);
}
bool sensorPop(SensorEvent &event) { return events && xQueueReceive(events,&event,0)==pdTRUE; }
