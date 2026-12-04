#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "Display.h"

namespace {
Adafruit_SSD1306 oled(128,Config::OLED_HEIGHT,&Wire,-1,400000,400000);
bool present=false;
uint8_t address=0;
uint32_t lastDraw=0;
}
bool displayBegin() {
  if(!Config::OLED_ENABLED || Config::ROLE==2) return false;
  if(!Wire.begin(Pins::I2C_SDA,Pins::I2C_SCL,400000)) return false;
  Wire.setTimeOut(10);
  for(uint8_t a=0x3C;a<=0x3D;++a) {
    Wire.beginTransmission(a);
    if(Wire.endTransmission()==0) { address=a; break; }
  }
  if(!address) { Serial0.println("OLED absent at 0x3C/0x3D; continuing with Serial Monitor."); return false; }
  present=oled.begin(SSD1306_SWITCHCAPVCC,address,true,false);
  if(present) { oled.clearDisplay(); oled.setTextSize(1); oled.setTextColor(SSD1306_WHITE); }
  Serial0.printf("OLED %s, address=0x%02X, expected SSD1306 128x%d.\n",present?"ready":"failed",address,Config::OLED_HEIGHT);
  return present;
}
void displayUpdate(const Game &g,bool simulated,const char *health,bool force) {
  if(!present) return;
  uint32_t now=millis();
  if(!force && uint32_t(now-lastDraw)<100) return;
  lastDraw=now;
  Wire.beginTransmission(address);
  if(Wire.endTransmission()!=0) {
    present=false; Serial0.println("OLED disconnected; Serial Monitor remains available."); return;
  }
  oled.clearDisplay(); oled.setCursor(0,0);
  oled.printf("%s %s %s\n",Config::ROLE==0?"LOCAL":"CTRL",modeName(g.mode),simulated?"SIM":"HW");
  unsigned number=g.stats.total+(g.running()?1:0);
  if(number>g.limit) number=g.limit;
  oled.printf("%s T%u %u/%u\n",stateName(g.state),g.activeTarget,number,g.limit);
  oled.printf("Last: %s\n",outcomeName(g.last));
  oled.printf("Correct:%u Wrong:%u\n",g.stats.correct,g.stats.wrong);
  oled.printf("Miss:%u Timeout:%u\n",g.stats.miss,g.stats.timeout);
  unsigned accuracy=g.stats.accuracyTenths();
  oled.printf("Acc:%u.%u%% Streak:%u\n",accuracy/10,accuracy%10,g.stats.streak);
  oled.println(health);
  oled.print("START  MODE  MISS");
  oled.display();
}
