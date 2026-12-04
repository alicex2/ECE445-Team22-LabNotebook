#include <Arduino.h>
#include <WiFi.h>
#include "esp_now.h"
#include "esp_wifi.h"
#include "esp_mac.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "Config.h"
#include "Radio.h"

namespace {
QueueHandle_t incoming=nullptr;
portMUX_TYPE guard=portMUX_INITIALIZER_UNLOCKED;
uint32_t drops=0, sendErrors=0;
bool enabled=false;
bool validMac(const uint8_t mac[6]) {
  uint8_t any=0; for(int i=0;i<6;++i) any|=mac[i];
  return any && !(mac[0]&1);
}
void receive(const esp_now_recv_info_t *info,const uint8_t *bytes,int length) {
  if(!info || length!=sizeof(Packet)) return;
  Packet p; memcpy(&p,bytes,sizeof(p));
  if(p.magic!=0x34345454UL || p.version!=1 || p.source>3) return;
  if(memcmp(info->src_addr,Config::MACS[p.source],6)!=0) return;
  if(Config::ROLE==1 && (p.source<1 || p.source>Config::CONTROLLER_TARGET_COUNT)) return;
  if(Config::ROLE==2 && p.source!=0) return;
  if(xQueueSend(incoming,&p,0)!=pdTRUE) {
    portENTER_CRITICAL(&guard); ++drops; portEXIT_CRITICAL(&guard);
  }
}
}
void readStationMac(uint8_t mac[6]) { esp_read_mac(mac,ESP_MAC_WIFI_STA); }
bool radioBegin() {
  if(Config::ROLE==0) return false;
  uint8_t own=Config::ROLE==1?0:Config::TARGET_ID, actual[6];
  readStationMac(actual);
  if(memcmp(actual,Config::MACS[own],6)!=0) {
    Serial0.println("RADIO disabled: set this board's STA MAC in Config.h (use info)."); return false;
  }
  uint8_t first=Config::ROLE==1?1:0;
  uint8_t last=Config::ROLE==1?Config::CONTROLLER_TARGET_COUNT:0;
  for(uint8_t i=first;i<=last;++i) {
    if(!validMac(Config::MACS[i])) { Serial0.printf("RADIO disabled: MACS[%u] is missing/invalid.\n",i); return false; }
    if(memcmp(Config::MACS[own],Config::MACS[i],6)==0) {
      Serial0.println("RADIO disabled: own MAC equals peer MAC."); return false;
    }
    for(uint8_t j=first;j<i;++j) if(memcmp(Config::MACS[j],Config::MACS[i],6)==0) {
      Serial0.println("RADIO disabled: duplicate peer MAC."); return false;
    }
  }
  incoming=xQueueCreate(32,sizeof(Packet));
  if(!incoming) return false;
  if(!WiFi.mode(WIFI_STA)) return false;
  WiFi.setSleep(false);
  if(esp_wifi_set_channel(Config::RADIO_CHANNEL,WIFI_SECOND_CHAN_NONE)!=ESP_OK) return false;
  if(esp_now_init()!=ESP_OK || esp_now_register_recv_cb(receive)!=ESP_OK) return false;
  for(uint8_t i=first;i<=last;++i) {
    esp_now_peer_info_t peer={};
    memcpy(peer.peer_addr,Config::MACS[i],6);
    peer.channel=Config::RADIO_CHANNEL; peer.ifidx=WIFI_IF_STA; peer.encrypt=false;
    esp_err_t err=esp_now_add_peer(&peer);
    if(err!=ESP_OK && err!=ESP_ERR_ESPNOW_EXIST) {
      Serial0.printf("RADIO peer error %u: %s\n",i,esp_err_to_name(err)); return false;
    }
  }
  enabled=true;
  Serial0.printf("ESP-NOW ready: channel=%u, unencrypted lab/test network.\n",Config::RADIO_CHANNEL);
  return true;
}
bool radioSend(uint8_t destination,const Packet &p) {
  if(!enabled || destination>3) return false;
  esp_err_t err=esp_now_send(Config::MACS[destination],reinterpret_cast<const uint8_t*>(&p),sizeof(p));
  if(err!=ESP_OK) ++sendErrors;
  return err==ESP_OK;
}
bool radioPop(Packet &packet) { return incoming && xQueueReceive(incoming,&packet,0)==pdTRUE; }
uint32_t radioDropped() { portENTER_CRITICAL(&guard); uint32_t n=drops; portEXIT_CRITICAL(&guard); return n; }
uint32_t radioSendErrors() { return sendErrors; }
