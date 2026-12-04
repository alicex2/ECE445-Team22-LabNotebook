#pragma once
#include <stdint.h>

enum class Mode : uint8_t { Rapid, Serve };
enum class State : uint8_t { Idle, Arming, Active, Gap, Finished, Fault };
enum class Outcome : uint8_t { None, Correct, Wrong, Miss, Timeout };
struct Statistics {
  uint16_t correct=0, wrong=0, miss=0, timeout=0, total=0, streak=0, best=0;
  uint16_t accuracyTenths() const {
    return total ? static_cast<uint16_t>((1000UL*correct + total/2)/total) : 0;
  }
};

// Hardware-independent scoring. Every completed trial is resolved at most once.
// unsigned subtraction deliberately tolerates millis() wraparound.
class Game {
public:
  State state=State::Idle;
  Mode mode=Mode::Rapid;
  Outcome last=Outcome::None;
  Statistics stats;
  uint16_t limit=20;
  uint8_t targetCount=1, activeTarget=0, previousTarget=0;
  uint32_t trial=0, stateSince=0;
  uint32_t windowMs=3000, gapMs=600;

  void start(Mode m, uint16_t rounds, uint8_t count, uint32_t now) {
    mode=m; limit=rounds; targetCount=count; stats={}; last=Outcome::None;
    activeTarget=previousTarget=0; state=State::Gap; stateSince=now-gapMs;
    // trial deliberately survives round resets to reject old input.
  }
  bool nextDue(uint32_t now) const {
    return state==State::Gap && uint32_t(now-stateSince)>=gapMs;
  }
  bool prepare(uint32_t now, uint32_t random) {
    if (!nextDue(now) || targetCount<1 || targetCount>3) return false;
    if (targetCount==1) activeTarget=1;
    else if (mode==Mode::Serve) {
      // Cover every enabled location within the first targetCount serves.
      activeTarget=previousTarget ? 1+previousTarget%targetCount : 1+random%targetCount;
    }
    else if (previousTarget==0) activeTarget=1+random%targetCount;
    else {
      activeTarget=1+random%(targetCount-1);
      if (activeTarget>=previousTarget) ++activeTarget;
    }
    previousTarget=activeTarget;
    if (++trial==0) ++trial;
    state=State::Arming; stateSince=now;
    return true;
  }
  bool activate(uint32_t now) {
    if (state!=State::Arming) return false;
    state=State::Active; stateSince=now; return true;
  }
  bool hit(uint8_t source, uint32_t eventTrial, uint32_t now) {
    if (state!=State::Active || eventTrial!=trial || source<1 || source>targetCount) return false;
    if (mode==Mode::Rapid && uint32_t(now-stateSince)>=windowMs) return false;
    finish(source==activeTarget?Outcome::Correct:Outcome::Wrong, now); return true;
  }
  bool miss(uint32_t now) {
    if (state!=State::Active) return false;
    if (mode==Mode::Rapid && uint32_t(now-stateSince)>=windowMs) return false;
    finish(Outcome::Miss, now); return true;
  }
  bool tick(uint32_t now) {
    if (state==State::Active && mode==Mode::Rapid && uint32_t(now-stateSince)>=windowMs) {
      finish(Outcome::Timeout, now); return true;
    }
    return false;
  }
  void stop(uint32_t now) { state=State::Idle; activeTarget=0; stateSince=now; }
  void fault(uint32_t now) { state=State::Fault; activeTarget=0; stateSince=now; }
  bool running() const { return state==State::Arming || state==State::Active || state==State::Gap; }
private:
  void finish(Outcome result, uint32_t now) {
    last=result; ++stats.total;
    if (result==Outcome::Correct) { ++stats.correct; ++stats.streak; if(stats.streak>stats.best) stats.best=stats.streak; }
    else { stats.streak=0; if(result==Outcome::Wrong) ++stats.wrong;
      else if(result==Outcome::Miss) ++stats.miss; else ++stats.timeout; }
    activeTarget=0; stateSince=now;
    state=stats.total>=limit?State::Finished:State::Gap;
  }
};

inline const char* modeName(Mode m) { return m==Mode::Rapid?"RAPID":"SERVE"; }
inline const char* stateName(State s) {
  switch(s) {
    case State::Idle:return "IDLE"; case State::Arming:return "ARMING";
    case State::Active:return "ACTIVE"; case State::Gap:return "GAP";
    case State::Finished:return "FINISHED"; case State::Fault:return "FAULT";
  } return "?";
}
inline const char* outcomeName(Outcome o) {
  switch(o) {
    case Outcome::None:return "--"; case Outcome::Correct:return "CORRECT";
    case Outcome::Wrong:return "WRONG"; case Outcome::Miss:return "MISS";
    case Outcome::Timeout:return "TIMEOUT";
  } return "?";
}
