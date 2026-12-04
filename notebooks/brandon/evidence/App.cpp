#include <Arduino.h>
#include <ctype.h>
#include <string.h>
#include "esp_system.h"
#include "esp_timer.h"
#include "Config.h"
#include "App.h"
#include "Game.h"
#include "Sensor.h"
#include "Radio.h"
#include "Display.h"
#include "Debug.h"

#if !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Select ESP32S3 Dev Module. This pin map is for ESP32-S3 only."
#endif

namespace {
Game game;
uint32_t bootId=0;
bool simulation=false, radioOK=false, sensorOK=false, adcMonitor=false;
uint16_t simulatedResults=0;
bool manualLed=false, ledState=false;
uint32_t manualLedAt=0, lastStats=0, lastSamples=0, lastCalibrationReport=0;
uint32_t lastSamplingProgress=0, lastSeenSamples=0;

struct Button {
  int pin; const char* name;
  bool raw=false, stable=false;
  uint32_t changedAt=0, presses=0;
  void begin() {
    pinMode(pin,Config::USE_INTERNAL_BUTTON_PULLUPS?INPUT_PULLUP:INPUT);
    raw=stable=digitalRead(pin)==LOW;
  }
  bool pressed(uint32_t now) {
    bool value=digitalRead(pin)==LOW;
    if(value!=raw) { raw=value; changedAt=now; }
    if(value!=stable && uint32_t(now-changedAt)>=Config::BUTTON_DEBOUNCE_MS) {
      stable=value;
      if(stable) { ++presses; Serial0.printf("BUTTON,%s,count=%lu\n",name,(unsigned long)presses); return true; }
    }
    return false;
  }
} startButton{Pins::START,"START"}, modeButton{Pins::MODE,"MODE"}, missButton{Pins::MISS,"MISS"};

struct Peer {
  uint32_t boot=0, seenAt=0, epoch=0, lastEvent=0;
  bool ready=false, fault=false;
} peers[4];
Message controlType=Message::Stop;
uint32_t controlSeq=1, controlTrial=0, controlAt=0, lastControlSend=0;
uint8_t controlActive=0, ackMask=0;
bool earlyHitValid=false;
Packet earlyHit;
// Target-side protocol state. A new controller epoch must first send STOP.
uint32_t controllerEpoch=0, targetSeq=0, targetTrial=0, lastControlSeen=0;
Message targetPhase=Message::Stop;
uint8_t selectedTarget=0;
bool targetArmed=false, targetFault=false;
uint32_t targetEventSeq=0, helloAt=0;
Packet pendingHit;
bool hitPending=false;
uint32_t hitSentAt=0, hitBeganAt=0;

// Controller-only, sequential command/response test. No synthetic score events.
struct LinkTest {
  bool running=false, waiting=false;
  uint8_t target=1;
  uint16_t sent=0, received=0;
  uint32_t run=0, sentAt=0, nextAt=0, maximumUs=0;
  int64_t sentUs=0;
  uint64_t totalUs=0;
} linkTest;

void printStatus();
void stopGame(const char* reason);
void faultGame(const char* reason);
void nextTrial();
void sendControls();
void scoreHit(const Packet &p);
void serviceLinkTest();
void beginLinkTest();
void cancelLinkTest(const char* reason) {
  if(linkTest.running) Serial0.printf("LINKTEST ABORTED: %s; incomplete run is not a pass.\n",reason);
  linkTest.running=false; linkTest.waiting=false;
}

const char* roleName() { return Config::ROLE==0?"LOCAL_TEST":Config::ROLE==1?"CONTROLLER":"TARGET"; }
uint8_t allMask() { return static_cast<uint8_t>((1U<<Config::CONTROLLER_TARGET_COUNT)-1); }
void setLed(bool on) {
  if(on!=ledState) { ledState=on; digitalWrite(Pins::LED_GATE,on?HIGH:LOW); }
}
void updateOutputs() {
  if(manualLed && uint32_t(millis()-manualLedAt)>=2000) manualLed=false;
  bool selected=Config::ROLE==2 ? targetArmed && selectedTarget==Config::TARGET_ID :
    Config::ROLE==0 && game.state==State::Active && game.activeTarget==1;
  setLed(selected || manualLed);
  bool active=Config::ROLE==2?targetArmed:game.state==State::Active;
  digitalWrite(Pins::STATUS_LED,active || (millis()%2000)<100 ? HIGH:LOW);
}
void issueControl(Message kind) {
  controlType=kind; ++controlSeq; if(!controlSeq) ++controlSeq;
  controlTrial=game.trial; controlActive=game.activeTarget;
  controlAt=millis(); ackMask=0; earlyHitValid=false;
  sendControls();
}
void sendControls() {
  if(Config::ROLE!=1 || !radioOK) return;
  lastControlSend=millis();
  for(uint8_t id=1;id<=Config::CONTROLLER_TARGET_COUNT;++id) {
    if(!peers[id].boot) continue;
    Packet p; p.type=controlType; p.source=0; p.active=controlActive;
    p.epoch=bootId; p.targetBoot=peers[id].boot; p.commandSeq=controlSeq; p.trial=controlTrial;
    radioSend(id,p);
  }
}
void logScore(uint8_t source,bool simulated) {
  if(simulated) ++simulatedResults;
  unsigned a=game.stats.accuracyTenths();
  Serial0.printf("RESULT,epoch=%lu,trial=%lu,source=%u,outcome=%s,simulated=%u,C=%u,W=%u,M=%u,TO=%u,total=%u,accuracy=%u.%u%%,streak=%u,best=%u\n",
    (unsigned long)bootId,(unsigned long)game.trial,source,outcomeName(game.last),simulated,
    game.stats.correct,game.stats.wrong,game.stats.miss,game.stats.timeout,game.stats.total,
    a/10,a%10,game.stats.streak,game.stats.best);
  sensorArm(false,bootId,game.trial);
  if(Config::ROLE==1) issueControl(Message::Stop);
  updateOutputs();
  if(game.state==State::Finished) {
    Serial0.printf("SESSION COMPLETE. %u results; %u simulated. Type status, or start for a new session.\n",
      game.stats.total,simulatedResults);
  }
}
void scoreHit(const Packet &p) {
  if(game.hit(p.source,p.trial,millis())) logScore(p.source,simulation || (p.flags&FLAG_SIMULATED));
  else Serial0.printf("HIT NOT SCORED: state=%s, event_trial=%lu, current_trial=%lu.\n",
    stateName(game.state),(unsigned long)p.trial,(unsigned long)game.trial);
}
void stopGame(const char* reason) {
  cancelLinkTest(reason);
  game.stop(millis()); manualLed=false; sensorArm(false,bootId,game.trial);
  if(Config::ROLE==1) issueControl(Message::Stop);
  updateOutputs(); Serial0.printf("STOP: %s. Statistics retained until next start.\n",reason);
}
void faultGame(const char* reason) {
  game.fault(millis()); manualLed=false; sensorArm(false,bootId,game.trial);
  if(Config::ROLE==1) issueControl(Message::Stop);
  updateOutputs(); Serial0.printf("FAULT: %s. No miss/timeout added; fix it, then start a new session.\n",reason);
}
bool peersReady(bool explain) {
  if(!radioOK) { if(explain) Serial0.println("Cannot start: radio is not configured. Edit Config.h MACS/role and upload."); return false; }
  bool ready=true;
  for(uint8_t id=1;id<=Config::CONTROLLER_TARGET_COUNT;++id) {
    bool good=peers[id].boot && uint32_t(millis()-peers[id].seenAt)<Config::RADIO_TIMEOUT_MS &&
      peers[id].ready && !peers[id].fault && peers[id].epoch==bootId;
    if(!good) {
      ready=false;
      if(explain) Serial0.printf("Target %u not ready: powered, calibrated, MAC/ID/channel correct, STOP sync received?\n",id);
    }
  }
  return ready;
}
void startGame() {
  if(Config::ROLE==2) { Serial0.println("TARGET role: start the session on the controller."); return; }
  if(linkTest.running) { Serial0.println("Link test running. Wait for LINKTEST COMPLETE or type stop."); return; }
  if(game.running()) { Serial0.println("Already running. Type stop to end this session."); return; }
  if(Config::ROLE==0 && !simulation && (!sensorOK || !sensorStatus().ready)) {
    Serial0.println("Cannot start hardware run: ADC not ready. Keep piezo still; use adc on / cal. For keyboard-only tests: sim3."); return;
  }
  if(Config::ROLE==1 && !peersReady(true)) return;
  simulatedResults=0; manualLed=false;
  uint8_t count=Config::ROLE==1?Config::CONTROLLER_TARGET_COUNT:simulation?3:1;
  game.start(game.mode,game.mode==Mode::Rapid?Config::RAPID_TRIALS:Config::SERVE_TRIALS,count,millis());
  Serial0.printf("START,%s,targets=%u,trials=%u,simulation=%u\n",modeName(game.mode),count,game.limit,simulation);
  if(Config::ROLE==0 && simulation) Serial0.println("SIMULATION: 1/2/3 are keyboard hits. J3 represents target 1 only; targets 2/3 are virtual.");
  nextTrial(); // Activate local trial before the next serial command can be read.
}
void nextTrial() {
  if(!game.prepare(millis(),esp_random())) return;
  Serial0.printf("TRIAL,%lu,target=%u,state=ARMING,mode=%s\n",(unsigned long)game.trial,game.activeTarget,modeName(game.mode));
  if(Config::ROLE==1) issueControl(Message::Prepare);
  else {
    sensorArm(!simulation,bootId,game.trial);
    game.activate(millis()); updateOutputs();
    Serial0.printf("ACTIVE,target=%u,window_ms=%lu,%s\n",game.activeTarget,
      (unsigned long)(game.mode==Mode::Rapid?game.windowMs:0),game.mode==Mode::Rapid?"timed trial":"no serve timeout; hit or press MISS");
  }
}
void changeMode(Mode mode) {
  if(Config::ROLE==2) { Serial0.println("Set the game mode on the controller."); return; }
  if(game.running()) { Serial0.println("MODE not changed: stop the current session first."); return; }
  game.mode=mode; game.limit=mode==Mode::Rapid?Config::RAPID_TRIALS:Config::SERVE_TRIALS;
  Serial0.printf("MODE,%s\n",modeName(mode));
}
void manualMiss() {
  if(Config::ROLE==2) { Serial0.println("Use MISS on the controller."); return; }
  if(game.miss(millis())) logScore(0,simulation);
  else Serial0.printf("MISS not scored: state=%s. Type start and wait for ACTIVE.\n",stateName(game.state));
}
void hello() {
  if(Config::ROLE!=2 || !radioOK) return;
  SensorStatus s=sensorStatus();
  Packet p; p.type=Message::Hello; p.source=Config::TARGET_ID; p.targetBoot=bootId;
  p.epoch=controllerEpoch; p.trial=targetTrial; p.commandSeq=targetSeq;
  p.flags=(s.ready?FLAG_READY:0) | (targetFault?FLAG_FAULT:0);
  radioSend(0,p); helloAt=millis();
}
void targetAck(const Packet &command,uint8_t error) {
  Packet ack=command;
  ack.type=Message::Ack; ack.source=Config::TARGET_ID; ack.targetBoot=bootId; ack.error=error;
  ack.flags=sensorStatus().ready?FLAG_READY:0;
  radioSend(0,ack);
}
void handleTargetCommand(const Packet &p) {
  if(p.targetBoot!=bootId) return;
  if(p.type==Message::Ping) {
    if(p.epoch!=controllerEpoch || targetArmed) return;
    Packet pong=p; pong.type=Message::Pong; pong.source=Config::TARGET_ID;
    radioSend(0,pong);
    return;
  }
  if(p.type==Message::HitAck) {
    if(hitPending && p.epoch==pendingHit.epoch && p.trial==pendingHit.trial && p.eventSeq==pendingHit.eventSeq) {
      Serial0.printf("HIT_ACK,event=%lu,ack_round_trip_ms=%lu (not one-way latency)\n",
        (unsigned long)p.eventSeq,(unsigned long)(millis()-hitBeganAt));
      hitPending=false;
    }
    return;
  }
  if(p.type!=Message::Stop && p.type!=Message::Prepare && p.type!=Message::Activate) return;
  if(p.epoch!=controllerEpoch) {
    if(p.type!=Message::Stop) { targetAck(p,1); return; }
    controllerEpoch=p.epoch; targetSeq=0; hitPending=false; targetArmed=false;
    sensorArm(false,controllerEpoch,0);
  }
  if(int32_t(p.commandSeq-targetSeq)<0) return; // Never roll back on a delayed command.
  if(p.commandSeq==targetSeq) {
    if(p.type!=targetPhase) return;
    lastControlSeen=millis();
    targetAck(p,targetFault?4:0); // Duplicate command does not rearm detector/trial.
    return;
  }
  if(p.type==Message::Activate) {
    if(targetPhase!=Message::Prepare || p.trial!=targetTrial || p.active!=selectedTarget || !sensorStatus().ready) {
      targetAck(p,2); return;
    }
    targetArmed=true; targetFault=false;
    sensorArm(true,controllerEpoch,p.trial);
  } else {
    targetArmed=false; sensorArm(false,controllerEpoch,p.trial);
    if(p.type==Message::Prepare && (!sensorStatus().ready || p.active<1 || p.active>3)) {
      updateOutputs(); targetAck(p,3); return;
    }
    if(p.type==Message::Prepare && hitPending && pendingHit.trial!=p.trial) {
      // A subsequent trial closes the earlier one even if its HIT_ACK was lost.
      hitPending=false;
    }
    targetFault=false;
  }
  targetSeq=p.commandSeq; targetTrial=p.trial; selectedTarget=p.active; targetPhase=p.type;
  lastControlSeen=millis(); manualLed=false; updateOutputs(); targetAck(p,0);
  Serial0.printf("CONTROL,kind=%u,trial=%lu,selected=%u,armed=%u\n",unsigned(p.type),(unsigned long)targetTrial,selectedTarget,targetArmed);
}
void handleControllerPacket(const Packet &p) {
  const uint8_t id=p.source;
  if(id<1 || id>Config::CONTROLLER_TARGET_COUNT) return;
  if(p.type==Message::Hello) {
    bool changed=peers[id].boot && peers[id].boot!=p.targetBoot;
    bool first=peers[id].boot!=p.targetBoot;
    if(first) peers[id].lastEvent=0;
    peers[id].boot=p.targetBoot; peers[id].seenAt=millis(); peers[id].epoch=p.epoch;
    peers[id].ready=p.flags&FLAG_READY; peers[id].fault=p.flags&FLAG_FAULT;
    if(changed && game.running()) faultGame("target rebooted during session");
    if(changed && linkTest.running) cancelLinkTest("target rebooted");
    if(first) { Serial0.printf("TARGET %u online, boot=%lu, ADC ready=%u\n",id,(unsigned long)p.targetBoot,peers[id].ready); sendControls(); }
    return;
  }
  if(p.targetBoot!=peers[id].boot || p.epoch!=bootId) return;
  if(p.type==Message::Pong) {
    if(!linkTest.running || !linkTest.waiting || id!=linkTest.target ||
       p.commandSeq!=linkTest.run || p.eventSeq!=linkTest.sent) return;
    if(uint32_t(millis()-linkTest.sentAt)>=200) return;
    uint32_t us=static_cast<uint32_t>(esp_timer_get_time()-linkTest.sentUs);
    ++linkTest.received; linkTest.totalUs+=us;
    if(us>linkTest.maximumUs) linkTest.maximumUs=us;
    linkTest.waiting=false; linkTest.nextAt=millis()+20;
    Serial0.printf("LINK,target=%u,seq=%u,ok=1,rtt_us=%lu\n",id,linkTest.sent,(unsigned long)us);
    return;
  }
  if(p.type==Message::Ack) {
    if(p.commandSeq!=controlSeq || p.trial!=controlTrial) return;
    if(p.error) return; // Retry until ready or fail visibly at timeout.
    ackMask|=1U<<(id-1);
    if(ackMask==allMask() && game.state==State::Arming) {
      if(controlType==Message::Prepare) issueControl(Message::Activate);
      else if(controlType==Message::Activate) {
        game.activate(millis());
        Serial0.printf("ACTIVE,target=%u,all %u targets acknowledged\n",game.activeTarget,Config::CONTROLLER_TARGET_COUNT);
        if(earlyHitValid) { Packet hit=earlyHit; earlyHitValid=false; scoreHit(hit); }
      }
    }
    return;
  }
  if(p.type!=Message::Hit) return;
  Packet ack=p; ack.type=Message::HitAck; ack.source=0; radioSend(id,ack);
  if(peers[id].lastEvent && int32_t(p.eventSeq-peers[id].lastEvent)<=0) return;
  peers[id].lastEvent=p.eventSeq;
  Serial0.printf("RADIO_HIT,source=%u,trial=%lu,event=%lu,target_local_us=%lu,delta=%u,simulated=%u\n",
    id,(unsigned long)p.trial,(unsigned long)p.eventSeq,(unsigned long)p.stampUs,p.delta,!!(p.flags&FLAG_SIMULATED));
  if((p.flags&FLAG_SIMULATED) && !simulation) { Serial0.println("Injected hit rejected: enable sim on at controller for bench testing."); return; }
  if(p.trial!=game.trial || p.commandSeq!=controlSeq || controlType!=Message::Activate) {
    Serial0.println("Stale/inactive-trial event acknowledged but not scored."); return;
  }
  debugMark(); // Receipt of a new, eligible radio hit; not a synchronized clock estimate.
  if(game.state==State::Arming) {
    if(!earlyHitValid) { earlyHit=p; earlyHitValid=true; }
  } else scoreHit(p);
}
void transmitHit(const SensorEvent &event,bool injected) {
  if(hitPending) { Serial0.println("Another hit awaits ACK; new event not transmitted."); return; }
  if(injected) debugMark();
  pendingHit=Packet{}; pendingHit.type=Message::Hit; pendingHit.source=Config::TARGET_ID;
  pendingHit.epoch=event.epoch; pendingHit.trial=event.trial; pendingHit.targetBoot=bootId;
  pendingHit.commandSeq=targetSeq; pendingHit.eventSeq=++targetEventSeq;
  pendingHit.stampUs=event.stampUs; pendingHit.delta=event.delta;
  pendingHit.flags=injected?FLAG_SIMULATED:0;
  hitPending=true; hitBeganAt=hitSentAt=millis(); radioSend(0,pendingHit);
}
void beginLinkTest() {
  if(Config::ROLE!=1) { Serial0.println("linktest runs on the CONTROLLER only."); return; }
  if(game.running() || linkTest.running) { Serial0.println("Type stop before linktest."); return; }
  if(!radioOK) { Serial0.println("Cannot test: radio configuration failed; check info and MACs."); return; }
  for(uint8_t id=1;id<=Config::CONTROLLER_TARGET_COUNT;++id) {
    if(!peers[id].boot || uint32_t(millis()-peers[id].seenAt)>=Config::RADIO_TIMEOUT_MS) {
      Serial0.printf("Cannot test: target %u has no recent HELLO. Check power, role, MACs, channel.\n",id); return;
    }
  }
  issueControl(Message::Stop);
  uint32_t nextRun=linkTest.run+1; if(!nextRun) ++nextRun;
  linkTest=LinkTest{}; linkTest.run=nextRun; linkTest.running=true; linkTest.nextAt=millis()+300;
  Serial0.println("LINKTEST BEGIN: 100 single-attempt PING/PONG exchanges per target, 200 ms deadline. RTT is NOT one-way hit latency.");
}
void serviceLinkTest() {
  if(!linkTest.running) return;
  uint32_t now=millis();
  if(linkTest.waiting) {
    if(uint32_t(now-linkTest.sentAt)<200) return;
    linkTest.waiting=false; linkTest.nextAt=now+20;
    Serial0.printf("LINK,target=%u,seq=%u,ok=0,reason=200ms_timeout\n",linkTest.target,linkTest.sent);
  }
  if(int32_t(now-linkTest.nextAt)<0) return;
  if(linkTest.sent==100) {
    Serial0.printf("LINK_SUMMARY,target=%u,sent=100,received=%u,lost=%u,mean_rtt_us=%lu,max_rtt_us=%lu,bench_99_of_100=%s\n",
      linkTest.target,linkTest.received,100-linkTest.received,
      (unsigned long)(linkTest.received?linkTest.totalUs/linkTest.received:0),
      (unsigned long)linkTest.maximumUs,linkTest.received>=99?"PASS":"FAIL");
    if(++linkTest.target>Config::CONTROLLER_TARGET_COUNT) {
      linkTest.running=false; Serial0.println("LINKTEST COMPLETE. Save the summaries; separately verify sensor hits and physical timing."); return;
    }
    linkTest.sent=linkTest.received=0; linkTest.totalUs=0; linkTest.maximumUs=0;
  }
  Packet p; p.type=Message::Ping; p.source=0; p.epoch=bootId;
  p.targetBoot=peers[linkTest.target].boot; p.commandSeq=linkTest.run; p.eventSeq=++linkTest.sent;
  linkTest.sentAt=now; linkTest.sentUs=esp_timer_get_time(); linkTest.waiting=true;
  radioSend(linkTest.target,p);
}
void serviceNetwork() {
  if(!radioOK) return;
  Packet p; unsigned budget=32;
  while(budget-- && radioPop(p)) {
    if(Config::ROLE==1) handleControllerPacket(p);
    else handleTargetCommand(p);
  }
  uint32_t now=millis();
  if(Config::ROLE==1) {
    serviceLinkTest();
    uint32_t interval=game.state==State::Arming?Config::RADIO_RETRY_MS:Config::RADIO_HEARTBEAT_MS;
    if(uint32_t(now-lastControlSend)>=interval) sendControls();
    if(game.state==State::Arming && uint32_t(now-controlAt)>=Config::RADIO_TIMEOUT_MS) faultGame("activation ACK missing");
    if(game.running() && !peersReady(false)) faultGame("target offline, uncalibrated, rebooted, or link lease expired");
  } else {
    if(uint32_t(now-helloAt)>=Config::RADIO_HEARTBEAT_MS) hello();
    if(targetArmed && (uint32_t(now-lastControlSeen)>=Config::RADIO_TIMEOUT_MS || !sensorStatus().ready)) {
      targetArmed=false; targetFault=true; sensorArm(false,controllerEpoch,targetTrial); updateOutputs();
      Serial0.println("TARGET FAULT: controller heartbeat lost or ADC not ready; LED off."); hello();
    }
    if(hitPending && uint32_t(now-hitBeganAt)>=2000) {
      hitPending=false; Serial0.println("HIT DELIVERY FAILED: no application ACK in 2 seconds.");
    } else if(hitPending && uint32_t(now-hitSentAt)>=Config::RADIO_RETRY_MS) {
      hitSentAt=now; radioSend(0,pendingHit);
    }
  }
}
void serviceSensor() {
  if(Config::ROLE==1 || !sensorOK) return;
  SensorStatus s=sensorStatus();
  if(s.samples!=lastSeenSamples) { lastSeenSamples=s.samples; lastSamplingProgress=millis(); }
  if(!s.calibrating && s.calibration!=lastCalibrationReport) {
    lastCalibrationReport=s.calibration;
    Serial0.printf("CALIBRATION %s: baseline=%u, noise_peak=%u, threshold=%u, min=%u, max=%u.\n",
      s.ready?"READY":"FAILED",s.baseline,s.noise,s.threshold,s.minimum,s.maximum);
    if(!s.ready) Serial0.println("Keep piezo still; check 3.3V/AFE/TP8 and soldering, then cal. Do not hide a rail/noise fault by raising the threshold.");
  }
  bool stalled=uint32_t(millis()-lastSamplingProgress)>250;
  if(Config::ROLE==0 && game.running() && !simulation && (!s.ready || stalled)) faultGame("ADC unavailable or sampling stalled");
  if(Config::ROLE==2 && targetArmed && stalled) {
    targetArmed=false; targetFault=true; sensorArm(false,controllerEpoch,targetTrial); updateOutputs(); hello();
    Serial0.println("TARGET FAULT: ADC sampling stalled.");
  }
  SensorEvent event;
  while(sensorPop(event)) {
    Serial0.printf("PIEZO,local_us=%lu,delta=%u,armed=%u,trial=%lu\n",
      (unsigned long)event.stampUs,event.delta,event.armed,(unsigned long)event.trial);
    if(Config::ROLE==0) {
      if(simulation) { Serial0.println("Physical piezo observed; scoring disabled during keyboard simulation."); continue; }
      if(event.armed && event.epoch==bootId && game.state==State::Active && event.trial==game.trial) {
        Packet hit; hit.source=1; hit.trial=event.trial; scoreHit(hit);
      } else Serial0.println("Piezo works, but no matching ACTIVE trial. Type start; wait for the target LED.");
    } else if(event.armed && targetArmed && event.epoch==controllerEpoch && event.trial==targetTrial) {
      transmitHit(event,false);
    } else Serial0.println("Piezo observed while target is not armed; no radio hit sent.");
  }
  if(adcMonitor && uint32_t(millis()-lastStats)>=1000) {
    uint32_t elapsed=millis()-lastStats;
    uint32_t rate=uint64_t(s.samples-lastSamples)*1000/elapsed;
    Serial0.printf("ADC,raw=%u,baseline=%u,noise=%u,threshold=%u,ready=%u,rate=%lu/s,overflows=%lu,event_drops=%lu\n",
      s.raw,s.baseline,s.noise,s.threshold,s.ready,(unsigned long)rate,(unsigned long)s.overflows,(unsigned long)s.dropped);
    lastSamples=s.samples; lastStats=millis();
  }
}
void help() {
  Serial0.println("\nCommands (115200 baud; Newline recommended):");
  Serial0.println("  info / status / help");
  Serial0.println("  linktest: CONTROLLER idle-only, 100 command/response exchanges per target");
  Serial0.println("  start / stop / mode rapid / mode serve / miss");
  Serial0.println("  sim3 (LOCAL_TEST only): 3 virtual targets, keyboard scoring");
  Serial0.println("  sim on / sim off: permit/block explicitly simulated hits; change only when stopped");
  Serial0.println("  1 / 2 / 3: simulated hit at that target (requires simulation enabled)");
  Serial0.println("  cal: 2-second quiet piezo calibration; only while idle/unarmed");
  Serial0.println("  threshold 200: change ADC-count threshold and recalibrate (10..2000)");
  Serial0.println("  adc on / adc off: one diagnostic line/second");
  Serial0.println("  led on / led off: idle-only J3 test, auto-off after 2 seconds");
  Serial0.println("  inject: TARGET only, sends a SIMULATED hit during an active radio trial");
  Serial0.println("Physical buttons: START=start/stop; MODE=change mode while stopped; MISS=score miss and advance.");
  Serial0.println("A real piezo is not a pushbutton. It is read on GPIO1, not on J6.");
}
void info() {
  uint8_t mac[6]; readStationMac(mac);
  Serial0.printf("\nTable Tennis Trainer v1.1 | role=%s | target_id=%u | boot=%lu\n",roleName(),Config::TARGET_ID,(unsigned long)bootId);
  Serial0.printf("Build %s %s | targets=%u channel=%u rapid_ms=%lu gap_ms=%lu threshold=%u\n",
    __DATE__,__TIME__,Config::CONTROLLER_TARGET_COUNT,Config::RADIO_CHANNEL,
    (unsigned long)Config::RAPID_WINDOW_MS,(unsigned long)Config::BETWEEN_TRIALS_MS,Config::INITIAL_HIT_THRESHOLD);
  Serial0.printf("STA MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
  Serial0.printf("Chip=%s rev=%u | detected flash=%lu bytes | PSRAM=%lu bytes | reset reason=%d\n",
    ESP.getChipModel(),ESP.getChipRevision(),(unsigned long)ESP.getFlashChipSize(),(unsigned long)ESP.getPsramSize(),int(esp_reset_reason()));
  Serial0.println("UART0: TX GPIO43 / RX GPIO44, 115200. USB CDC is not used by this PCB.");
  Serial0.println("Pins: ADC1 LED6 START10 MODE9 MISS8 STATUS11 SDA4 SCL5.");
  Serial0.printf("GPIO7/J7.4 timing markers=%u. Keep this output free of external drivers.\n",Config::TIMING_MARKERS);
  Serial0.println("Boot is idle; all target LEDs stay off until start or led on.");
  if(Config::ROLE==0) Serial0.println("LOCAL_TEST: one physical sensor/LED, always target 1. sim3 supplies three virtual targets.");
  if(ESP.getFlashChipSize()!=4UL*1024*1024) Serial0.println("Check the module marking and Arduino flash/partition settings; the supplied build was compiled for N4 / 4MB.");
}
void printStatus() {
  unsigned a=game.stats.accuracyTenths();
  Serial0.printf("STATUS,role=%s,mode=%s,state=%s,target=%u,trial=%lu,simulation=%u\n",
    roleName(),modeName(game.mode),stateName(game.state),game.activeTarget,(unsigned long)game.trial,simulation);
  Serial0.printf("C=%u W=%u MISS=%u TIMEOUT=%u TOTAL=%u ACC=%u.%u%% STREAK=%u BEST=%u SIM_RESULTS=%u\n",
    game.stats.correct,game.stats.wrong,game.stats.miss,game.stats.timeout,game.stats.total,a/10,a%10,
    game.stats.streak,game.stats.best,simulatedResults);
  Serial0.printf("BUTTONS active-low: START=%d MODE=%d MISS=%d; debounced counts=%lu/%lu/%lu\n",
    digitalRead(Pins::START),digitalRead(Pins::MODE),digitalRead(Pins::MISS),
    (unsigned long)startButton.presses,(unsigned long)modeButton.presses,(unsigned long)missButton.presses);
  if(Config::ROLE!=1) {
    SensorStatus s=sensorStatus();
    Serial0.printf("ADC running=%u cal=%u ready=%u raw=%u baseline=%u noise=%u threshold=%u samples=%lu drops=%lu overflow=%lu\n",
      s.running,s.calibrating,s.ready,s.raw,s.baseline,s.noise,s.threshold,
      (unsigned long)s.samples,(unsigned long)s.dropped,(unsigned long)s.overflows);
  }
  if(Config::ROLE==1) for(uint8_t id=1;id<=Config::CONTROLLER_TARGET_COUNT;++id)
    Serial0.printf("PEER %u boot=%lu ready=%u fault=%u age_ms=%lu synced=%u\n",id,(unsigned long)peers[id].boot,
      peers[id].ready,peers[id].fault,(unsigned long)(millis()-peers[id].seenAt),peers[id].epoch==bootId);
  if(Config::ROLE==2) Serial0.printf("TARGET armed=%u selected=%u trial=%lu fault=%u pending_hit=%u\n",
    targetArmed,selectedTarget,(unsigned long)targetTrial,targetFault,hitPending);
  Serial0.printf("Radio configured=%u RX drops=%lu send errors=%lu; free heap=%lu\n",radioOK,
    (unsigned long)radioDropped(),(unsigned long)radioSendErrors(),(unsigned long)ESP.getFreeHeap());
}
bool mayCalibrate() {
  if(Config::ROLE==1) { Serial0.println("Controller has no local sensor sampling. Calibrate each target using its serial connection."); return false; }
  if(game.running() || targetArmed) { Serial0.println("Stop the session before changing sensor calibration/threshold."); return false; }
  if(!sensorOK) { Serial0.println("ADC driver failed to start; reset and inspect the boot log."); return false; }
  return true;
}
void command(char *line) {
  while(*line==' ') ++line;
  size_t n=strlen(line); while(n && isspace(static_cast<unsigned char>(line[n-1]))) line[--n]=0;
  for(char *p=line;*p;++p) *p=static_cast<char>(tolower(static_cast<unsigned char>(*p)));
  if(!*line) return;
  if(!strcmp(line,"help") || !strcmp(line,"?")) help();
  else if(!strcmp(line,"info")) info();
  else if(!strcmp(line,"status")) printStatus();
  else if(!strcmp(line,"linktest")) beginLinkTest();
  else if(!strcmp(line,"start")) startGame();
  else if(!strcmp(line,"stop")) {
    if(Config::ROLE==2) Serial0.println("Stop the session at the controller; target LEDs also turn off if its heartbeat is lost.");
    else stopGame("serial command");
  }
  else if(!strcmp(line,"mode rapid")) changeMode(Mode::Rapid);
  else if(!strcmp(line,"mode serve")) changeMode(Mode::Serve);
  else if(!strcmp(line,"mode")) changeMode(game.mode==Mode::Rapid?Mode::Serve:Mode::Rapid);
  else if(!strcmp(line,"miss")) manualMiss();
  else if(!strcmp(line,"sim on") || !strcmp(line,"sim off") || !strcmp(line,"sim3")) {
    if(Config::ROLE==2) Serial0.println("Use sim on at controller, then inject here for a labeled radio test event.");
    else if(game.running()) Serial0.println("Stop the session before changing simulation mode.");
    else if(!strcmp(line,"sim3") && Config::ROLE!=0) Serial0.println("sim3 requires LOCAL_TEST role; sim on permits injections in the wireless controller role.");
    else { simulation=strcmp(line,"sim off")!=0; Serial0.printf("SIMULATION %s. The next session's logs/display will show this setting.\n",simulation?"ON":"OFF"); }
  }
  else if(n==1 && line[0]>='1' && line[0]<='3') {
    if(Config::ROLE==2) Serial0.println("Use inject on a target, or type 1/2/3 at the controller.");
    else if(!simulation) Serial0.println("Keyboard hit blocked. For a clearly labeled software test, stop then type sim3 (local) or sim on (controller).");
    else { Packet p; p.source=line[0]-'0'; p.trial=game.trial; p.flags=FLAG_SIMULATED; scoreHit(p); }
  }
  else if(!strcmp(line,"cal")) {
    if(mayCalibrate()) { manualLed=false; setLed(false); sensorCalibrate(); Serial0.println("CALIBRATING: keep the piezo still for 2 seconds."); }
  }
  else if(!strncmp(line,"threshold ",10)) {
    unsigned value=0; char extra=0;
    if(sscanf(line,"threshold %u %c",&value,&extra)!=1 || value<10 || value>2000) Serial0.println("Use threshold 10..2000 (raw 12-bit ADC counts).");
    else if(mayCalibrate()) { manualLed=false; setLed(false); sensorCalibrate(value); Serial0.println("Threshold changed; hold still for 2-second recalibration. This setting resets on reboot; edit Config.h to keep it."); }
  }
  else if(!strcmp(line,"adc on") || !strcmp(line,"adc off")) {
    adcMonitor=!strcmp(line,"adc on"); lastStats=millis(); lastSamples=sensorStatus().samples;
    Serial0.printf("ADC reporting %s\n",adcMonitor?"ON":"OFF");
  }
  else if(!strcmp(line,"led on") || !strcmp(line,"led off")) {
    if(game.running() || targetArmed) Serial0.println("LED override blocked while a trial is running.");
    else { manualLed=!strcmp(line,"led on"); manualLedAt=millis(); updateOutputs(); Serial0.printf("J3 LED %s (2-second auto-off).\n",manualLed?"ON":"OFF"); }
  }
  else if(!strcmp(line,"inject")) {
    if(Config::ROLE!=2 || !targetArmed) Serial0.println("inject requires an armed TARGET role. Start a trial at the controller first.");
    else { SensorEvent e{controllerEpoch,targetTrial,static_cast<uint32_t>(esp_timer_get_time()),0,true}; transmitHit(e,true); }
  }
  else Serial0.println("Unknown command. Type help.");
}
void serviceSerial() {
  static char line[80]; static size_t used=0;
  static bool overflow=false; static uint32_t lastCharacter=0;
  unsigned budget=160;
  while(Serial0.available() && budget--) {
    char c=static_cast<char>(Serial0.read()); lastCharacter=millis();
    if(c=='\r' || c=='\n') {
      if(!overflow && used) { line[used]=0; command(line); }
      used=0; overflow=false;
    } else if(c=='\b' || c==127) { if(used) --used; }
    else if(c>=32 && c<=126 && !overflow) {
      if(used<sizeof(line)-1) line[used++]=c;
      else { overflow=true; Serial0.println("Command too long; send newline and try again."); }
    }
  }
  // Arduino Monitor with "No line ending" also works for a pasted command.
  if(used && !overflow && uint32_t(millis()-lastCharacter)>200) { line[used]=0; command(line); used=0; }
}
}

void appSetup() {
  debugBegin();
  pinMode(Pins::LED_GATE,OUTPUT); digitalWrite(Pins::LED_GATE,LOW);
  pinMode(Pins::STATUS_LED,OUTPUT); digitalWrite(Pins::STATUS_LED,LOW);
  Serial0.begin(Config::SERIAL_BAUD,SERIAL_8N1,Pins::UART_RX,Pins::UART_TX);
  delay(200); // UART does not wait for a USB CDC connection.
  bootId=esp_random(); if(!bootId) bootId=1;
  game.windowMs=Config::RAPID_WINDOW_MS; game.gapMs=Config::BETWEEN_TRIALS_MS;
  startButton.begin(); modeButton.begin(); missButton.begin();
  info();
  if(Config::ROLE!=1) {
    sensorOK=sensorBegin(); lastSamplingProgress=millis();
    Serial0.println(sensorOK?"ADC sampling configured at 20000/s. Automatic calibration: keep piezo still for 2 seconds.":"ADC initialization FAILED. Hardware scoring disabled; inspect errors above.");
  }
  radioOK=radioBegin();
  displayBegin();
  if(Config::ROLE==2) hello();
  help();
  Serial0.println("READY FOR COMMANDS. Type info if you missed the boot log.");
}
void appLoop() {
  serviceNetwork();
  serviceSensor();
  // Expire a rapid trial before accepting newly received serial/button input.
  if(Config::ROLE!=2 && game.tick(millis())) logScore(0,simulation);
  serviceSerial();
  uint32_t now=millis();
  if(startButton.pressed(now)) {
    if(Config::ROLE==2) Serial0.println("START action belongs to the controller.");
    else if(game.running()) stopGame("START button"); else startGame();
  }
  if(modeButton.pressed(now)) changeMode(game.mode==Mode::Rapid?Mode::Serve:Mode::Rapid);
  if(missButton.pressed(now)) manualMiss();
  if(Config::ROLE!=2 && game.nextDue(millis())) nextTrial();
  updateOutputs();
  char health[22];
  if(Config::ROLE==1) snprintf(health,sizeof(health),"NET: %s",peersReady(false)?"READY":"CHECK TARGETS");
  else {
    SensorStatus s=sensorStatus();
    snprintf(health,sizeof(health),"ADC: %s",s.calibrating?"CALIBRATING":s.ready?"READY":"CHECK AFE");
  }
  displayUpdate(game,simulation,health);
  delay(1);
}
