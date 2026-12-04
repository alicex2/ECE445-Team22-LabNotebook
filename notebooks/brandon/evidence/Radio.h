#pragma once
#include <stdint.h>
enum class Message : uint8_t { Hello=1, Stop, Prepare, Activate, Ack, Hit, HitAck, Ping, Pong };
constexpr uint8_t FLAG_READY=1, FLAG_SIMULATED=2, FLAG_FAULT=4;
struct __attribute__((packed)) Packet {
  uint32_t magic=0x34345454UL; // TT44
  uint8_t version=1;
  Message type=Message::Hello;
  uint8_t source=0, active=0;
  uint32_t epoch=0, targetBoot=0, commandSeq=0, trial=0, eventSeq=0, stampUs=0;
  uint16_t delta=0;
  uint8_t flags=0, error=0;
};
static_assert(sizeof(Packet)<=250, "Keep packets compatible with ESP-NOW v1");
bool radioBegin();
bool radioSend(uint8_t destination, const Packet &packet);
bool radioPop(Packet &packet);
uint32_t radioDropped();
uint32_t radioSendErrors();
void readStationMac(uint8_t mac[6]);
