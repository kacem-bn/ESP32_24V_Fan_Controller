// fan_controller.ino -- ESP32 24 V Fan Controller, Revision 3 candidate firmware
//
// STATUS: CANDIDATE (SensorB: SHT40 on I2C replaces the DHT11, 2026-11-25). The control logic (fan_logic.h), the SHT40
// frame decoder (sensor_sht40.h) and the status mapping (sensor_adapter.h) were exercised on a host PC with unit tests
// (test/). 2026-11-26: compiled for the ESP32 target with arduino-cli 1.5.1 and arduino-esp32 core 3.3.10
// (FQBN esp32:esp32:esp32, "ESP32 Dev Module"), see 05_Test_Reports/Rev3_Firmware_Build_2026-11-26.txt.
// It has NOT been run on hardware.
// The previous DHT11 implementation is kept only in the historical backup folder, not in this sketch.
//
// Behaviour (project brief sections 4 and 11):
//   1. Relay output is set OFF before anything else (and a 100 kohm pull-down on the MOSFET gate
//      holds it OFF while the pin is high-impedance during reset and boot).
//   2. The SHT40 (I2C 0x44, GPIO21 SDA / GPIO22 SCL) is read every SAMPLE_INTERVAL_MS (>= MIN_SAMPLE_INTERVAL_MS).
//   3. Hysteresis: ON at >= T_ON_C, OFF at <= T_OFF_C, otherwise keep the last state.
//   4. The relay stays OFF until the first valid reading.
//   5. Failed / checksum-invalid / out-of-range reads are counted and logged; MAX_CONSEC_FAILURES (3) in a row, or no
//      valid reading for more than STALE_MS (15 s), force the relay OFF immediately (fan_logic.h update()). A single
//      bad read does not switch the fan (corrected comment 2026-11-26; behaviour unchanged).
//   6. Ordinary relay changes are at least MIN_SWITCH_INTERVAL_MS apart.
//   7. Serial log (115200): ms, temperature, humidity, sensor status, commanded fan, fault.
//   8. Loop watchdog (2026-11-26): the loop task is registered with the ESP-IDF task watchdog (core 3.3.10 default
//      5 s, panic -> reset). A hung loop therefore resets the chip; during reset GPIO26 is high-impedance and R2
//      (100 kohm) holds the MOSFET gate low, so the relay drops out (fail-OFF).
//
// Target: Arduino-ESP32 core (ASSUMPTION: 2.x or 3.x; only digitalRead/Write, micros, millis and
// Serial are used, no core-specific APIs). Board: "ESP32 Dev Module" for an ESP32-DevKitC.
// No Wi-Fi/Bluetooth is started: product limitation PL-1 (config.h refuses to build if RADIO_ENABLED is not 0).
// The SHT40 reads the local board air, not necessarily the ambient; it is not a safety-rated sensor; this is a learning demonstrator.
//
// Programming (Rev 3 schematic 2026-11-26): through the DevKit's own USB connector (CP2102N + auto-reset). JP1 may
// stay fitted when the DevKit's VBUS diode D3 (BAT760) is present (official DevKitC V4); otherwise remove JP1 first.
// J4 is a service header: TXD0/RXD0 pass through R7/R8 (1 kohm) because the DevKit's CP2102N drives RXD0 directly,
// so J4 is suitable for monitoring the log (J4 pin 2 = ESP32 TX) and for EN/IO0 access, not as the main upload path.

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "fan_logic.h"
#include "sensor_sht40.h"
#include "sensor_adapter.h"

#if RADIO_ENABLED
#error "Rev 3 product limitation PL-1: Wi-Fi/Bluetooth must stay disabled (RADIO_ENABLED 0)."
#endif

using namespace fanlogic;

static Config g_cfg;
static State  g_state;
static uint32_t g_last_sample_ms = 0;
static bool     g_first_sample_done = false;

static inline void relay_apply(bool on) {
  const int active   = RELAY_ACTIVE_LEVEL;
  const int inactive = (active == HIGH) ? LOW : HIGH;
  digitalWrite(PIN_RELAY_DRV, on ? active : inactive);
}

// ---- SHT40 read (I2C, address 0x44). One high-precision measurement per call (about 10 ms with the wait).
//   sht40::read() returns the CRC-checked frame; sensoradapter::classify() maps it to the ReadStatus values the
//   existing fail-safe logic already handles (bus failure -> TIMEOUT, CRC -> CHECKSUM, outside window -> RANGE).
//   UNVERIFIED ON HARDWARE.
static ReadStatus sht40_read(float& t, float& h) {
  const sht40::Reading r = sht40::read(Wire);
  return sensoradapter::classify(r, g_cfg, t, h);
}

static const char* status_name(ReadStatus s) {
  switch (s) {
    case ReadStatus::OK: return "OK";
    case ReadStatus::TIMEOUT: return "TIMEOUT";
    case ReadStatus::CHECKSUM: return "CHECKSUM";
    case ReadStatus::RANGE: return "RANGE";
  }
  return "?";
}

void setup() {
  // 1) Safe output state FIRST, before Serial or the sensor.
  digitalWrite(PIN_RELAY_DRV, (RELAY_ACTIVE_LEVEL == HIGH) ? LOW : HIGH);
  pinMode(PIN_RELAY_DRV, OUTPUT);
  relay_apply(false);

  Serial.begin(SERIAL_BAUD);
  delay(50);

  g_cfg.t_on_c = T_ON_C;               g_cfg.t_off_c = T_OFF_C;
  g_cfg.min_switch_interval_ms = MIN_SWITCH_INTERVAL_MS;
  g_cfg.stale_ms = STALE_MS;           g_cfg.max_consecutive_failures = MAX_CONSEC_FAILURES;
  g_cfg.t_min_valid_c = T_MIN_VALID_C; g_cfg.t_max_valid_c = T_MAX_VALID_C;
  g_cfg.h_min_valid = H_MIN_VALID;     g_cfg.h_max_valid = H_MAX_VALID;

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);   // external 4.7 kohm pull-ups R4/R5 to 3V3
  Wire.setClock(I2C_CLOCK_HZ);
  if (!sht40::softReset(Wire)) Serial.println(F("# WARNING: SHT40 did not acknowledge soft reset"));
  delay(2);                               // sensor ready within 1 ms after soft reset [G]

  Serial.println(F("# ESP32 24V fan controller Rev3 candidate firmware (not hardware-tested)"));
  Serial.printf("# GPIO: relay drive=%d i2c sda=%d scl=%d (SHT40 0x%02X) | T_ON=%.1f T_OFF=%.1f sample=%lu ms min_switch=%lu ms\n",
                PIN_RELAY_DRV, PIN_I2C_SDA, PIN_I2C_SCL, (unsigned)sht40::ADDRESS, (double)T_ON_C, (double)T_OFF_C,
                (unsigned long)SAMPLE_INTERVAL_MS, (unsigned long)MIN_SWITCH_INTERVAL_MS);
  if (!config_valid(g_cfg)) Serial.println(F("# ERROR: invalid configuration, fan stays OFF"));
  Serial.println(F("# ms,temp_C,hum_pct,sensor,fan,fault,deferred"));

  // First read about 1 s after boot (the SHT40 itself is ready within 1 ms after power-up [G]; the delay is margin).
  g_last_sample_ms = millis() - SAMPLE_INTERVAL_MS + 1000UL;

  enableLoopWDT();   // arduino-esp32 core: adds the loop task to the task watchdog; the core feeds it before each loop()
}

void loop() {
  const uint32_t now = millis();
  Sample smp = {false, ReadStatus::OK, 0.0f, 0.0f};
  uint32_t interval = SAMPLE_INTERVAL_MS < MIN_SAMPLE_INTERVAL_MS ? MIN_SAMPLE_INTERVAL_MS : SAMPLE_INTERVAL_MS;

  if ((uint32_t)(now - g_last_sample_ms) >= interval) {
    g_last_sample_ms = now;
    smp.attempted = true;
    smp.status = sht40_read(smp.temp_c, smp.hum_pct);
    g_first_sample_done = true;
  }

  const bool before = g_state.fan_on;
  update(g_state, g_cfg, now, smp);
  relay_apply(g_state.fan_on);

  if (smp.attempted || before != g_state.fan_on) {
    Serial.printf("%lu,%.1f,%.1f,%s,%s,%s,%s\n",
                  (unsigned long)now,
                  (double)g_state.last_temp_c, (double)g_state.last_hum_pct,
                  smp.attempted ? status_name(smp.status) : "-",
                  g_state.fan_on ? "ON" : "OFF",
                  fault_name(g_state.fault),
                  g_state.deferred ? "deferred" : "-");
  }
  delay(20);
}
