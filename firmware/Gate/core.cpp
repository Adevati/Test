#include "core.h"

#include <string.h>

const char* roleName(uint8_t role) {
  switch (role) {
    case ROLE_FINISH: return "Finish";
    case ROLE_START:  return "Start";
    case ROLE_SPLIT1: return "Split 1";
    case ROLE_SPLIT2: return "Split 2";
    case ROLE_SPLIT3: return "Split 3";
    default:          return "New gate";
  }
}

int64_t frameEndUs(int64_t readUs, int bytesStillQueued, uint16_t frameRateHz) {
  if (bytesStillQueued <= 0) return readUs;
  const int64_t byteUs = 87;            // 10 bits at 115200 baud
  const int64_t sendUs = 9 * byteUs;    // one frame on the wire
  int64_t frameUs = frameRateHz ? 1000000 / frameRateHz : 4000;
  if (frameUs < sendUs) frameUs = sendUs;
  const int whole = bytesStillQueued / 9;  // complete later frames
  const int part = bytesStillQueued % 9;   // the first bytes of the frame arriving now
  int64_t back;
  if (part > 0)  // that frame began part bytes ago, (whole + 1) frame periods after ours
    back = part * byteUs + (int64_t)(whole + 1) * frameUs - sendUs;
  else           // the newest complete frame ended about now
    back = (int64_t)whole * frameUs;
  return readUs - back;
}

void cleanText(const char* in, char* out, size_t outSize) {
  if (outSize == 0) return;
  size_t n = 0;
  bool space = false;
  for (const char* p = in ? in : ""; *p && n + 1 < outSize; ++p) {
    const char c = *p;
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '-' || c == '.' || c == '\'' || c == '_';
    if (c == ' ' || c == '\t') {
      space = n > 0;  // collapse runs of spaces, drop leading ones
      continue;
    }
    if (!ok) continue;
    if (space) {
      if (n + 2 >= outSize) break;  // no room for the space and the next word
      out[n++] = ' ';
    }
    space = false;
    out[n++] = c;
  }
  out[n] = 0;
}

bool Dedup::seen(uint32_t id, uint16_t seq) {
  for (uint8_t i = 0; i < used_; ++i)
    if (ids_[i] == id && seqs_[i] == seq) return true;
  ids_[next_] = id;
  seqs_[next_] = seq;
  next_ = (uint8_t)((next_ + 1) % N);
  if (used_ < N) ++used_;
  return false;
}

static uint32_t usToMs(int64_t us) { return us <= 0 ? 0 : (uint32_t)((us + 500) / 1000); }

void RunTimer::setOneGate(bool on) {
  if (on != oneGate_) {
    oneGate_ = on;
    state_ = READY;
    lateFinishUs_ = 0;
  }
}

RunTimer::Ev RunTimer::start(int64_t tUs) {
  state_ = RUNNING;
  t0_ = tUs;
  cur_ = RunResult{};
  lateFinishUs_ = 0;
  return EV_STARTED;
}

RunTimer::Ev RunTimer::finish(int64_t tUs) {
  cur_.ms = usToMs(tUs - t0_);
  state_ = DONE;
  finishUs_ = tUs;
  lateFinishUs_ = 0;
  ++runs_;
  return EV_FINISHED;
}

RunTimer::Ev RunTimer::onBreak(uint8_t role, int64_t tUs, int64_t nowUs) {
  const int64_t minRunUs = (int64_t)MIN_RUN_MS * 1000;
  if (oneGate_) {
    if (role != ROLE_FINISH) return EV_NONE;
    if (state_ == RUNNING)
      return tUs - t0_ >= (int64_t)MIN_LAP_MS * 1000 ? finish(tUs) : EV_NONE;
    if (state_ == DONE && tUs - finishUs_ < (int64_t)MIN_LAP_MS * 1000) return EV_NONE;
    return start(tUs);
  }

  switch (role) {
    case ROLE_START: {
      if (state_ == RUNNING) return EV_NONE;
      if (state_ == DONE && tUs < finishUs_) return EV_NONE;  // older than the last finish
      const int64_t late = lateFinishUs_;
      if (late != 0 && late - tUs >= minRunUs && late - tUs <= maxRunUs_ &&
          nowUs - late <= (int64_t)LATE_FINISH_MS * 1000) {
        // The start message was held up and the finish got here first.
        start(tUs);
        return finish(late);
      }
      return start(tUs);
    }
    case ROLE_FINISH:
      if (state_ == RUNNING) {
        if (tUs - t0_ < minRunUs) return EV_NONE;
        return finish(tUs);
      }
      lateFinishUs_ = tUs;
      return EV_NONE;
    case ROLE_SPLIT1:
    case ROLE_SPLIT2:
    case ROLE_SPLIT3: {
      if (state_ != RUNNING) return EV_NONE;
      const int k = role - ROLE_SPLIT1;
      if (cur_.split[k] != 0 || tUs - t0_ < (int64_t)MIN_SPLIT_MS * 1000) return EV_NONE;
      cur_.split[k] = usToMs(tUs - t0_);
      return EV_SPLIT;
    }
    default:
      return EV_NONE;
  }
}

RunTimer::Ev RunTimer::cancel() {
  if (state_ != RUNNING) return EV_NONE;
  state_ = READY;
  return EV_CANCELLED;
}

RunTimer::Ev RunTimer::update(int64_t nowUs) {
  if (state_ == RUNNING && nowUs - t0_ > maxRunUs_) {
    state_ = READY;
    return EV_TIMEOUT;
  }
  return EV_NONE;
}

uint32_t RunTimer::elapsedMs(int64_t nowUs) const {
  if (state_ == RUNNING) return usToMs(nowUs - t0_);
  if (state_ == DONE) return cur_.ms;
  return 0;
}

uint32_t Records::bestFor(const char* name, const char* course) const {
  for (uint16_t i = 0; i < nb_; ++i)
    if (strcmp(bests_[i].name, name) == 0 && strcmp(bests_[i].course, course) == 0)
      return bests_[i].ms;
  return 0;
}

uint8_t Records::add(RunRec r, int32_t* deltaMs) {
  r.name[sizeof(r.name) - 1] = 0;
  r.course[sizeof(r.course) - 1] = 0;
  r.flags = 0;
  if (deltaMs) *deltaMs = 0;

  if (r.name[0]) {
    BestRec* b = nullptr;
    for (uint16_t i = 0; i < nb_; ++i)
      if (strcmp(bests_[i].name, r.name) == 0 && strcmp(bests_[i].course, r.course) == 0)
        b = &bests_[i];
    if (b) {
      if (deltaMs) *deltaMs = (int32_t)r.ms - (int32_t)b->ms;
      if (r.ms < b->ms) {
        b->ms = r.ms;
        r.flags |= RF_PB;
      }
    } else {
      // New runner/course pair. When the table is full, reuse the last slot.
      b = nb_ < MAX_BESTS ? &bests_[nb_++] : &bests_[MAX_BESTS - 1];
      memset(b, 0, sizeof(*b));
      memcpy(b->name, r.name, sizeof(b->name));
      memcpy(b->course, r.course, sizeof(b->course));
      b->ms = r.ms;
      r.flags |= RF_FIRST;
    }
  }

  const size_t keep = n_ < HISTORY_RUNS ? n_ : HISTORY_RUNS - 1;
  memmove(&runs_[1], &runs_[0], keep * sizeof(RunRec));
  runs_[0] = r;
  n_ = (uint16_t)(keep + 1);
  return r.flags;
}

void Records::clearHistory() {
  n_ = 0;
  memset(runs_, 0, sizeof(runs_));
}

void Records::clearAll() {
  n_ = 0;
  nb_ = 0;
  memset(runs_, 0, sizeof(runs_));
  memset(bests_, 0, sizeof(bests_));
}

void Records::fixup() {
  if (n_ > HISTORY_RUNS) n_ = 0;
  if (nb_ > MAX_BESTS) nb_ = 0;
  for (uint16_t i = 0; i < n_; ++i) {
    runs_[i].name[sizeof(runs_[i].name) - 1] = 0;
    runs_[i].course[sizeof(runs_[i].course) - 1] = 0;
  }
  for (uint16_t i = 0; i < nb_; ++i) {
    bests_[i].name[sizeof(bests_[i].name) - 1] = 0;
    bests_[i].course[sizeof(bests_[i].course) - 1] = 0;
  }
}
