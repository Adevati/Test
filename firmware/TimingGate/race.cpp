#include "race.h"

const char* RaceTimer::modeName(Mode m) {
  switch (m) {
    case Mode::Gate: return "GATE";
    case Mode::Lap: return "LAP";
    case Mode::Pad: return "PAD";
    case Mode::Countdown: return "COUNT";
    case Mode::Solo: return "SOLO";
    default: return "?";
  }
}

namespace {
const Mode kOneGateModes[] = {Mode::Countdown, Mode::Solo, Mode::Lap};
const Mode kAllModes[] = {Mode::Gate, Mode::Lap, Mode::Pad, Mode::Countdown, Mode::Solo};

const Mode* modeList(bool oneGate, int* n) {
  *n = oneGate ? 3 : 5;
  return oneGate ? kOneGateModes : kAllModes;
}
}  // namespace

Mode RaceTimer::firstMode(bool oneGate) {
  int n;
  return modeList(oneGate, &n)[0];
}

bool RaceTimer::modeAllowed(Mode m, bool oneGate) {
  int n;
  const Mode* l = modeList(oneGate, &n);
  for (int i = 0; i < n; ++i)
    if (l[i] == m) return true;
  return false;
}

Mode RaceTimer::nextMode(Mode m, bool oneGate) {
  int n;
  const Mode* l = modeList(oneGate, &n);
  for (int i = 0; i < n; ++i)
    if (l[i] == m) return l[(i + 1) % n];
  return l[0];
}

void RaceTimer::setSoloSeconds(int s) { soloS_ = s < 5 ? 5 : (s > 99 ? 99 : s); }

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
  cdSteps_ = mode_ == Mode::Solo ? soloS_ : 3;
  cdHoldMs_ = holdMs_;
  cdLastStep_ = 0;
  return cdSteps_ <= 3 ? SND_TICK : SND_CLICK;  // COUNT: "3"; SOLO: press acknowledged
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
    case Mode::Solo:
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
      if (mode_ == Mode::Countdown || mode_ == Mode::Solo) return beginCountdown(nowUs);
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
      if (step >= cdSteps_) {
        const int64_t goUs = cdStartUs_ + cdSteps_ * stepUs + (int64_t)cdHoldMs_ * 1000;
        if (nowUs < goUs) break;  // "SET": random hold before GO
        start(goUs + goOffsetUs_);
        return SND_GO;
      }
      if (step != cdLastStep_) {
        cdLastStep_ = step;
        const int left = cdSteps_ - step;
        if (left <= 3) return SND_TICK;            // 3, 2, 1
        if (left % 5 == 0) return SND_CHIRP;       // SOLO walk-back: a chirp every 5 s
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
  int v = cdSteps_ - (int)((nowUs - cdStartUs_) / stepUs);
  if (v < 1) return 0;  // SET hold
  if (v > cdSteps_) v = cdSteps_;
  return v;
}
