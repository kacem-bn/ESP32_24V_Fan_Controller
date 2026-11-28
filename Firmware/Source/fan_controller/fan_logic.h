// fan_logic.h  --  hardware-independent control logic (no Arduino dependencies)
// ESP32 24 V Fan Controller, Revision 3 candidate firmware.
// Host-testable: see ../test/test_fan_logic.cpp.
//
// STATUS: candidate. Written 2026-11-25 from the project brief section 4/11 and the
// Rev 3 schematic. NOT run on hardware. Thresholds and timings are provisional (see config.h).
#pragma once
#include <stdint.h>

namespace fanlogic {

// Result of one DHT11 read attempt (produced by the hardware driver in the .ino).
enum class ReadStatus : uint8_t {
  OK = 0,
  TIMEOUT,    // sensor did not answer / pulse timing failed
  CHECKSUM,   // 40-bit frame received but checksum mismatch
  RANGE       // checksum OK but value outside the configured plausible range
};

// Fault codes reported on Serial. NONE means "normal control".
enum class Fault : uint8_t {
  NONE = 0,
  WAITING_FIRST_READING,  // boot: no valid reading yet (fan forced OFF, not yet a failure)
  READ_TIMEOUT,
  READ_CHECKSUM,
  READ_RANGE,
  STALE_DATA,             // last valid reading older than stale_ms
  BAD_CONFIG              // t_on <= t_off or other invalid setting (fan forced OFF)
};

struct Config {
  float    t_on_c;                    // command fan ON when T >= t_on_c
  float    t_off_c;                   // command fan OFF when T <= t_off_c  (must be < t_on_c)
  uint32_t min_switch_interval_ms;    // minimum time between two ordinary relay state changes
  uint32_t stale_ms;                  // last valid reading older than this -> fault, fan OFF
  uint8_t  max_consecutive_failures;  // this many failed reads in a row -> fault, fan OFF
  float    t_min_valid_c, t_max_valid_c;  // plausibility window (DHT11 spec range, assumption A)
  float    h_min_valid,  h_max_valid;
};

struct Sample {            // one sensor attempt, handed to update()
  bool       attempted;    // false on loop passes with no new read
  ReadStatus status;
  float      temp_c;
  float      hum_pct;
};

struct State {
  bool     fan_on        = false;   // commanded relay state (false = relay de-energised)
  bool     have_valid    = false;
  uint32_t last_valid_ms = 0;
  bool     ever_changed  = false;
  uint32_t last_change_ms = 0;
  uint8_t  failures      = 0;
  float    last_temp_c   = 0.0f;
  float    last_hum_pct  = 0.0f;
  Fault    fault         = Fault::WAITING_FIRST_READING;
  bool     deferred      = false;   // a switch was wanted but held back by min_switch_interval_ms
};

inline bool config_valid(const Config& c) {
  return c.t_on_c > c.t_off_c &&
         c.t_min_valid_c < c.t_max_valid_c &&
         c.h_min_valid < c.h_max_valid &&
         c.max_consecutive_failures >= 1 &&
         c.stale_ms >= 1000;
}

// Decode a 5-byte DHT11 frame. Returns OK, CHECKSUM or RANGE.
// byte0 RH int, byte1 RH dec, byte2 T int, byte3 T dec (bit7 = sign on some revisions), byte4 checksum.
inline ReadStatus decode_dht11(const uint8_t b[5], const Config& c, float& t, float& h) {
  const uint8_t sum = (uint8_t)(b[0] + b[1] + b[2] + b[3]);
  if (sum != b[4]) return ReadStatus::CHECKSUM;
  h = (float)b[0] + (float)b[1] * 0.1f;
  t = (float)b[2] + (float)(b[3] & 0x7F) * 0.1f;
  if (b[3] & 0x80) t = -t;
  if (t < c.t_min_valid_c || t > c.t_max_valid_c || h < c.h_min_valid || h > c.h_max_valid)
    return ReadStatus::RANGE;
  return ReadStatus::OK;
}

namespace detail {
inline void set_off(State& s, uint32_t now) {   // fail-safe OFF: never delayed by the interval rule
  if (s.fan_on) { s.fan_on = false; s.ever_changed = true; s.last_change_ms = now; }
  s.deferred = false;
}
}  // namespace detail

// One control step. Call on every loop pass; pass attempted=false when no new read was made.
// now_ms is millis() (unsigned wrap-around safe).
inline void update(State& s, const Config& c, uint32_t now_ms, const Sample& smp) {
  if (!config_valid(c)) { s.fault = Fault::BAD_CONFIG; detail::set_off(s, now_ms); return; }

  if (smp.attempted) {
    if (smp.status == ReadStatus::OK) {
      s.failures = 0; s.have_valid = true; s.last_valid_ms = now_ms;
      s.last_temp_c = smp.temp_c; s.last_hum_pct = smp.hum_pct;
    } else {
      if (s.failures < 255) s.failures++;
      s.fault = (smp.status == ReadStatus::TIMEOUT)  ? Fault::READ_TIMEOUT
              : (smp.status == ReadStatus::CHECKSUM) ? Fault::READ_CHECKSUM
                                                     : Fault::READ_RANGE;
    }
  }

  // Fail-safe conditions (checked every pass, in this order)
  if (!s.have_valid) {
    if (s.failures == 0) s.fault = Fault::WAITING_FIRST_READING;
    if (s.failures >= c.max_consecutive_failures) { /* fault already set to the read error */ }
    detail::set_off(s, now_ms);
    return;
  }
  if ((uint32_t)(now_ms - s.last_valid_ms) > c.stale_ms) {
    s.fault = Fault::STALE_DATA; detail::set_off(s, now_ms); return;
  }
  if (s.failures >= c.max_consecutive_failures) {
    detail::set_off(s, now_ms); return;           // fault code = last read error
  }
  s.fault = Fault::NONE;

  // Hysteresis: retain last state between t_off and t_on
  bool want = s.fan_on;
  if (s.last_temp_c >= c.t_on_c) want = true;
  else if (s.last_temp_c <= c.t_off_c) want = false;

  if (want != s.fan_on) {
    const bool allowed = !s.ever_changed ||
                         (uint32_t)(now_ms - s.last_change_ms) >= c.min_switch_interval_ms;
    if (allowed) { s.fan_on = want; s.ever_changed = true; s.last_change_ms = now_ms; s.deferred = false; }
    else         { s.deferred = true; }
  } else {
    s.deferred = false;
  }
}

inline const char* fault_name(Fault f) {
  switch (f) {
    case Fault::NONE: return "OK";
    case Fault::WAITING_FIRST_READING: return "WAITING_FIRST_READING";
    case Fault::READ_TIMEOUT: return "READ_TIMEOUT";
    case Fault::READ_CHECKSUM: return "READ_CHECKSUM";
    case Fault::READ_RANGE: return "READ_RANGE";
    case Fault::STALE_DATA: return "STALE_DATA";
    case Fault::BAD_CONFIG: return "BAD_CONFIG";
  }
  return "?";
}

}  // namespace fanlogic
