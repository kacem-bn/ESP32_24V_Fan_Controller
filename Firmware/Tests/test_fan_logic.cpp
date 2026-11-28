// Host unit tests for fan_logic.h.  Build: g++ -std=c++11 -Wall -Wextra -I../fan_controller test_fan_logic.cpp -o t && ./t
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "fan_logic.h"
using namespace fanlogic;

static int fails = 0, checks = 0;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)

static Config cfg() {
  Config c; c.t_on_c = 30; c.t_off_c = 28; c.min_switch_interval_ms = 10000; c.stale_ms = 15000;
  c.max_consecutive_failures = 3; c.t_min_valid_c = 0; c.t_max_valid_c = 50; c.h_min_valid = 20; c.h_max_valid = 90;
  return c;
}
static Sample ok(float t, float h = 50) { Sample s = {true, ReadStatus::OK, t, h}; return s; }
static Sample bad(ReadStatus st)        { Sample s = {true, st, 0, 0}; return s; }
static Sample none()                    { Sample s = {false, ReadStatus::OK, 0, 0}; return s; }

int main() {
  Config c = cfg();

  { // boot: relay OFF, waiting
    State s; update(s, c, 1000, none());
    CHECK(!s.fan_on); CHECK(s.fault == Fault::WAITING_FIRST_READING);
  }
  { // between thresholds at boot -> OFF; reaching T_ON -> ON; hysteresis holds ON at 29; OFF at 28
    State s; update(s, c, 1000, ok(29));  CHECK(!s.fan_on); CHECK(s.fault == Fault::NONE);
    update(s, c, 6000, ok(30));           CHECK(s.fan_on);
    update(s, c, 11000, ok(29));          CHECK(s.fan_on);          // retained
    update(s, c, 17000, ok(28));          CHECK(!s.fan_on);         // 11 s after ON: allowed
  }
  { // minimum switch interval defers an ordinary change, then applies it
    State s; update(s, c, 0, ok(31)); CHECK(s.fan_on);               // first change allowed
    update(s, c, 5000, ok(27));       CHECK(s.fan_on); CHECK(s.deferred);
    update(s, c, 10000, none());      CHECK(!s.fan_on); CHECK(!s.deferred);
  }
  { // three failures in a row force OFF immediately even inside the interval
    State s; update(s, c, 0, ok(35)); CHECK(s.fan_on);
    update(s, c, 2000, bad(ReadStatus::TIMEOUT));  CHECK(s.fan_on);
    update(s, c, 4000, bad(ReadStatus::CHECKSUM)); CHECK(s.fan_on);
    update(s, c, 6000, bad(ReadStatus::TIMEOUT));  CHECK(!s.fan_on); CHECK(s.fault == Fault::READ_TIMEOUT);
    update(s, c, 8000, ok(35));       CHECK(s.failures == 0); CHECK(!s.fan_on); CHECK(s.deferred); // 2 s after the OFF
    update(s, c, 16000, none());      CHECK(s.fan_on);                                  // interval elapsed
  }
  { // stale data forces OFF
    State s; update(s, c, 0, ok(35)); CHECK(s.fan_on);
    update(s, c, 14000, none());      CHECK(s.fan_on);
    update(s, c, 15001, none());      CHECK(!s.fan_on); CHECK(s.fault == Fault::STALE_DATA);
  }
  { // never a valid reading and failures: stays OFF, fault reported
    State s;
    update(s, c, 1000, bad(ReadStatus::TIMEOUT)); CHECK(!s.fan_on);
    update(s, c, 3000, bad(ReadStatus::TIMEOUT)); update(s, c, 5000, bad(ReadStatus::TIMEOUT));
    CHECK(!s.fan_on); CHECK(s.fault == Fault::READ_TIMEOUT); CHECK(!s.have_valid);
  }
  { // invalid configuration: fan OFF
    Config b = cfg(); b.t_on_c = 28; b.t_off_c = 30; State s; s.fan_on = true;
    update(s, b, 0, ok(40)); CHECK(!s.fan_on); CHECK(s.fault == Fault::BAD_CONFIG);
  }
  { // millis() wrap-around
    State s; uint32_t t0 = 0xFFFFFFFFu - 3000u;
    update(s, c, t0, ok(31)); CHECK(s.fan_on);
    update(s, c, t0 + 5000u, ok(20)); CHECK(s.fan_on); CHECK(s.deferred);   // wrapped, only 5 s elapsed
    update(s, c, t0 + 10000u, none()); CHECK(!s.fan_on);
  }
  { // DHT11 decode: 55 %RH, 27 C ; checksum ; range ; sign bit
    uint8_t f[5] = {55, 0, 27, 0, 82}; float t = 0, h = 0;
    CHECK(decode_dht11(f, c, t, h) == ReadStatus::OK); CHECK(t == 27.0f); CHECK(h == 55.0f);
    f[4] = 83;                              CHECK(decode_dht11(f, c, t, h) == ReadStatus::CHECKSUM);
    uint8_t g[5] = {55, 0, 60, 0, 115};     CHECK(decode_dht11(g, c, t, h) == ReadStatus::RANGE);   // 60 C
    uint8_t n[5] = {55, 0, 5, 0x85, 0};     n[4] = (uint8_t)(n[0] + n[1] + n[2] + n[3]);
    CHECK(decode_dht11(n, c, t, h) == ReadStatus::RANGE);                                          // -5.5 C
    uint8_t d[5] = {60, 0, 29, 5, 94};      CHECK(decode_dht11(d, c, t, h) == ReadStatus::OK); CHECK(t > 29.49f && t < 29.51f);
  }
  printf("%d checks, %d failures\n", checks, fails);
  return fails ? 1 : 0;
}
