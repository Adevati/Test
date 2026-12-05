#include "race.h"

const char* RaceTimer::modeName(Mode m) {
  switch (m) {
    case Mode::Gate: return "GATE";
    case Mode::Lap: return "LAP";
    case Mode::Pad: return "PAD";
    case Mode::Countdown: return "COUNT";
    default: return "?";
  }
}

const char* RaceTimer::modeTag(Mode m) { return m == Mode::Countdown ? "CNT" : modeName(m); }

void RaceTimer::setMode(Mode m) {
  mode_ = m;
  bestMs_ = 0;
  reset();
}

void RaceTimer::reset() {
  state_ = RaceState::Ready;
  resultMs_ = 0;
}

bool RaceTimer::canStart(int64_t tUs) const {
  if (state_ == RaceState::Ready) return true;
  if (state_ == RaceState::Done) return tUs - finishUs_ >= (int64_t)cfg_.rearmMs * 1000;
  return false;
}

bool RaceTimer::finishOk(const Trigger& t, uint32_t minMs) const {
  return t.tUs - t0_ >= (int64_t)minMs * 1000;
}

Sound RaceTimer::start(int64_t tUs) {
  state_ = RaceState::Running;
  t0_ = tUs;
  resultMs_ = 0;
  return SND_START;
}

Sound RaceTimer::finish(int64_t tUs, int64_t nowUs) {
  const int64_t d = tUs - t0_;
  resultMs_ = d > 0 ? (uint32_t)(d / 1000) : 0;
  finishUs_ = tUs;
  doneAtUs_ = nowUs;
  state_ = RaceState::Done;
  ++runs_;
  if (bestMs_ == 0) {
    bestMs_ = resultMs_;
    return SND_FINISH;
  }
  if (resultMs_ < bestMs_) {
    bestMs_ = resultMs_;
    return SND_BEST;
  }
  return SND_FINISH;
}

Sound RaceTimer::beginCountdown(int64_t nowUs) {
  state_ = RaceState::Countdown;
  cdStartUs_ = nowUs;
  cdLastStep_ = 0;
  return SND_TICK;  // "3"
}

Sound RaceTimer::onTrigger(const Trigger& t, int64_t nowUs) {
  const bool hit = isHit(t.kind);

  switch (mode_) {
    case Mode::Gate:
      if (state_ == RaceState::Running) {
        if (hit && t.role == ROLE_FINISH && finishOk(t, cfg_.minRunMs)) return finish(t.tUs, nowUs);
        return SND_NONE;
      }
      if (hit && t.role == ROLE_START && canStart(t.tUs)) return start(t.tUs);
      break;

    case Mode::Lap:
      if (state_ == RaceState::Running) {
        if (hit && finishOk(t, cfg_.minLapMs)) return finish(t.tUs, nowUs);
        return SND_NONE;
      }
      if (hit && canStart(t.tUs)) return start(t.tUs);
      break;

    case Mode::Pad:
      if (state_ == RaceState::Running) {
        if (hit && t.role == ROLE_FINISH && finishOk(t, cfg_.minRunMs)) return finish(t.tUs, nowUs);
        return SND_NONE;
      }
      if (state_ == RaceState::Set) {
        if (t.role == ROLE_START && t.kind == EV_AUX_RELEASE) {
          if (t.tUs - padDownUs_ >= (int64_t)cfg_.padHoldMs * 1000) return start(t.tUs);
          state_ = RaceState::Ready;  // just a bump, not a real start
          return SND_CANCEL;
        }
        return SND_NONE;
      }
      if (t.role == ROLE_START && t.kind == EV_AUX_PRESS && canStart(t.tUs)) {
        state_ = RaceState::Set;
        padDownUs_ = t.tUs;
        return SND_CLICK;
      }
      break;

    case Mode::Countdown:
      if (state_ == RaceState::Running) {
        if (hit && t.role == ROLE_FINISH && finishOk(t, cfg_.minRunMs)) return finish(t.tUs, nowUs);
        return SND_NONE;
      }
      if (state_ == RaceState::Countdown) {
        if (t.role == ROLE_START && t.kind == EV_BEAM) {
          state_ = RaceState::FalseStart;
          faultUs_ = nowUs;
          return SND_FAULT;
        }
        return SND_NONE;
      }
      if (t.role == ROLE_START && t.kind == EV_AUX_PRESS && canStart(t.tUs)) return beginCountdown(nowUs);
      break;

    default:
      break;
  }
  // Nothing happened: chirp while idle so gates can be tested by waving a hand.
  if (state_ == RaceState::Ready && hit) return SND_CHIRP;
  return SND_NONE;
}

Sound RaceTimer::onButton(int64_t nowUs) {
  switch (state_) {
    case RaceState::Running:
      if (nowUs - t0_ >= (int64_t)cfg_.minRunMs * 1000) return finish(nowUs, nowUs);
      return SND_NONE;
    case RaceState::Ready:
    case RaceState::Done:
      if (mode_ == Mode::Countdown) return beginCountdown(nowUs);
      return start(nowUs);
    case RaceState::Set:
    case RaceState::Countdown:
      state_ = RaceState::Ready;
      return SND_CANCEL;
    case RaceState::FalseStart:
      state_ = RaceState::Ready;
      return SND_CLICK;
  }
  return SND_NONE;
}

Sound RaceTimer::update(int64_t nowUs) {
  switch (state_) {
    case RaceState::Countdown: {
      const int64_t stepUs = (int64_t)cfg_.countdownStepMs * 1000;
      const int step = (int)((nowUs - cdStartUs_) / stepUs);
      if (step >= 3) {
        start(cdStartUs_ + 3 * stepUs);
        return SND_GO;
      }
      if (step != cdLastStep_) {
        cdLastStep_ = step;
        return SND_TICK;
      }
      break;
    }
    case RaceState::FalseStart:
      if (nowUs - faultUs_ >= (int64_t)cfg_.falseStartShowMs * 1000) state_ = RaceState::Ready;
      break;
    case RaceState::Running:
      if (nowUs - t0_ >= (int64_t)cfg_.maxRunMs * 1000) {
        state_ = RaceState::Ready;
        return SND_CANCEL;
      }
      break;
    default:
      break;
  }
  return SND_NONE;
}

uint32_t RaceTimer::elapsedMs(int64_t nowUs) const {
  if (state_ == RaceState::Running) return nowUs > t0_ ? (uint32_t)((nowUs - t0_) / 1000) : 0;
  if (state_ == RaceState::Done) return resultMs_;
  return 0;
}

int RaceTimer::countdownValue(int64_t nowUs) const {
  const int64_t stepUs = (int64_t)cfg_.countdownStepMs * 1000;
  int v = 3 - (int)((nowUs - cdStartUs_) / stepUs);
  if (v < 1) v = 1;
  if (v > 3) v = 3;
  return v;
}
