// sensor_adapter.h - maps an SHT40 reading onto the existing fan_logic.h ReadStatus (host-testable, no Arduino dependency).
// STATUS: written 2026-11-25; host-tested only. The plausibility window is the SHT40 OPERATING range (config.h), not the
// recommended normal range (5..60 C, 20..80 %RH).
#pragma once
#include "fan_logic.h"
#include "sensor_sht40.h"

namespace sensoradapter {

// Returns OK and fills t/h, or the failure class the existing fail-safe logic already handles:
//   bus failure -> TIMEOUT, CRC failure -> CHECKSUM, value outside the configured window -> RANGE.
inline fanlogic::ReadStatus classify(const sht40::Reading& r, const fanlogic::Config& c, float& t, float& h) {
  using fanlogic::ReadStatus;
  if (!r.valid) return (r.status == sht40::STATUS_CRC) ? ReadStatus::CHECKSUM : ReadStatus::TIMEOUT;
  t = r.temperatureC;
  h = r.humidityRH;
  if (t < c.t_min_valid_c || t > c.t_max_valid_c || h < c.h_min_valid || h > c.h_max_valid)
    return ReadStatus::RANGE;
  return ReadStatus::OK;
}

}  // namespace sensoradapter
