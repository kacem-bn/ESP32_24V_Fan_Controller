// Host test for sensor_adapter.h (g++ -std=c++11 -Wall -Wextra -I../fan_controller test_sensor_adapter.cpp -o /tmp/t_adapter && /tmp/t_adapter)
#include <cstdio>
#include <cmath>
#include "sensor_adapter.h"
using namespace fanlogic;
static int fails = 0, checks = 0;
#define CHECK(c) do { ++checks; if (!(c)) { ++fails; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
// config.h values (SensorB window: SHT40 operating range)
static Config cfg() {
  Config c; c.t_on_c = 30; c.t_off_c = 28; c.min_switch_interval_ms = 10000; c.stale_ms = 15000;
  c.max_consecutive_failures = 3; c.t_min_valid_c = -40; c.t_max_valid_c = 125; c.h_min_valid = 0; c.h_max_valid = 100;
  return c;
}
static void mk(uint8_t f[6], uint16_t st, uint16_t sr) {
  f[0] = st >> 8; f[1] = st & 0xFF; f[2] = sht40::crc8(f, 2);
  f[3] = sr >> 8; f[4] = sr & 0xFF; f[5] = sht40::crc8(f + 3, 2);
}
int main() {
  Config c = cfg(); float t = 0, h = 0; uint8_t f[6];
  mk(f, 26214, 29360);                                   // 25.0 C, 50 %RH
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::OK);
  CHECK(std::fabs(t - 25.0f) < 0.01f); CHECK(std::fabs(h - 50.0f) < 0.01f);
  f[2] ^= 1;                                             // CRC error
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::CHECKSUM);
  CHECK(sensoradapter::classify(sht40::invalidReading(), c, t, h) == ReadStatus::TIMEOUT);   // bus failure
  mk(f, 65535, 29360);                                   // 130 C formula maximum: above 125 C window
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::RANGE);
  mk(f, 0, 29360);                                       // -45 C formula minimum: below -40 C window
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::RANGE);
  // 55 C (proposed maximum ambient) and 70 C are inside the operating window and must NOT be rejected
  mk(f, (uint16_t)((55.0f + 45.0f) / 175.0f * 65535.0f + 0.5f), 29360);
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::OK); CHECK(std::fabs(t - 55.0f) < 0.01f);
  mk(f, (uint16_t)((70.0f + 45.0f) / 175.0f * 65535.0f + 0.5f), 29360);
  CHECK(sensoradapter::classify(sht40::decode(f), c, t, h) == ReadStatus::OK);
  // end-to-end with the unchanged control logic: a valid hot reading turns the fan ON, a CRC failure x3 turns it OFF
  State s; Sample smp;
  mk(f, (uint16_t)((35.0f + 45.0f) / 175.0f * 65535.0f + 0.5f), 29360);
  smp.attempted = true; smp.status = sensoradapter::classify(sht40::decode(f), c, smp.temp_c, smp.hum_pct);
  update(s, c, 1000, smp); CHECK(s.fan_on);
  f[5] ^= 0x40;
  for (int i = 1; i <= 3; ++i) {
    smp.attempted = true; smp.status = sensoradapter::classify(sht40::decode(f), c, smp.temp_c, smp.hum_pct);
    update(s, c, 1000 + 2000u * i, smp);
  }
  CHECK(!s.fan_on); CHECK(s.fault == Fault::READ_CHECKSUM);
  std::printf("%d checks, %d failures\n", checks, fails);
  return fails ? 1 : 0;
}
