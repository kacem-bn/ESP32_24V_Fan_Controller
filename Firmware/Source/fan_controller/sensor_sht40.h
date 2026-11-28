// sensor_sht40.h - Sensirion SHT40 (SHT40-AD1B, I2C address 0x44) driver, Rev 3 "SensorB".
// Pure logic (CRC, frame decode, retry policy) is host-testable; the Wire access is compiled only when ARDUINO is defined.
// STATUS: written 2026-11-25 (v2: adds failure status) from the Sensirion SHT4x datasheet v7.3 (June 2026) text; host-tested only;
//   the Wire part has NOT been built for ESP32 and NOT run on hardware.
// Datasheet facts used [G]: address 0x44 (AD1B); command 0xFD = measure T&RH high precision; soft reset 0x94; read serial 0x89;
//   6-byte frame T_MSB T_LSB CRC RH_MSB RH_LSB CRC; CRC-8 poly 0x31, init 0xFF, no reflection, xor 0x00, CRC(0xBEEF)=0x92;
//   RH = -6 + 125*S/65535 ; T = -45 + 175*S/65535 ; cropping RH to 0..100 is advised; measurement max 8.3 ms (high precision);
//   quick-start waits 10 ms; sensor NACKs the read header while busy; no clock stretching; heater limited (not used here).
// NOT in the datasheet text read: decoupling value, maximum SCL clock. Rev 3 uses 100 kHz [A].
#pragma once
#include <stdint.h>
#include <stddef.h>

namespace sht40 {

constexpr uint8_t  ADDRESS            = 0x44;   // SHT40-AD1B [G]
constexpr uint8_t  CMD_MEASURE_HIGH   = 0xFD;   // [G]
constexpr uint8_t  CMD_SOFT_RESET     = 0x94;   // [G]
constexpr uint8_t  CMD_READ_SERIAL    = 0x89;   // [G]
constexpr uint16_t MEASURE_WAIT_MS    = 10;     // datasheet quick-start value; max conversion 8.3 ms [G]
constexpr uint8_t  READ_RETRIES       = 3;      // retry when the sensor NACKs while busy [A]
constexpr uint16_t RETRY_DELAY_MS     = 2;      // [A]
constexpr size_t   FRAME_BYTES        = 6;

// Failure classes (map to fanlogic::ReadStatus in sensor_adapter.h)
constexpr uint8_t  STATUS_OK  = 0;   // frame received and both CRCs correct
constexpr uint8_t  STATUS_BUS = 1;   // I2C transaction failed: NACK, short frame, bus error (maps to TIMEOUT)
constexpr uint8_t  STATUS_CRC = 2;   // frame received but a CRC is wrong (maps to CHECKSUM)

inline uint8_t crc8(const uint8_t* data, size_t len) {
  uint8_t crc = 0xFF;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b) crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
  }
  return crc;
}

struct Reading {
  bool    valid;        // false when the CRC failed or the transaction failed
  uint8_t status;       // STATUS_OK, STATUS_BUS or STATUS_CRC
  float   temperatureC; // -45 .. +130 (formula range); the specified range is narrower
  float   humidityRH;   // cropped to 0..100
  int16_t temperature_x10;  // deci-degrees C, rounded
  int16_t humidity_x10;     // deci-percent RH, rounded
};

inline Reading invalidReading(uint8_t status = STATUS_BUS) { Reading r; r.valid=false; r.status=status; r.temperatureC=0; r.humidityRH=0; r.temperature_x10=0; r.humidity_x10=0; return r; }

inline bool frameCrcOk(const uint8_t f[FRAME_BYTES]) {
  return crc8(f, 2) == f[2] && crc8(f + 3, 2) == f[5];
}

inline int16_t roundx10(float v) { float s = v * 10.0f; return (int16_t)(s >= 0 ? s + 0.5f : s - 0.5f); }

inline Reading decode(const uint8_t f[FRAME_BYTES]) {
  if (!frameCrcOk(f)) return invalidReading(STATUS_CRC);
  const uint16_t st = (uint16_t)((f[0] << 8) | f[1]);
  const uint16_t sr = (uint16_t)((f[3] << 8) | f[4]);
  Reading r; r.valid = true; r.status = STATUS_OK;
  r.temperatureC = -45.0f + 175.0f * (float)st / 65535.0f;
  float rh       =  -6.0f + 125.0f * (float)sr / 65535.0f;
  if (rh < 0.0f) { rh = 0.0f; }
  if (rh > 100.0f) { rh = 100.0f; }
  r.humidityRH = rh;
  r.temperature_x10 = roundx10(r.temperatureC);
  r.humidity_x10    = roundx10(r.humidityRH);
  return r;
}

}  // namespace sht40

#ifdef ARDUINO
#include <Arduino.h>
#include <Wire.h>
namespace sht40 {
// Call Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL); Wire.setClock(100000); once in setup().
inline bool softReset(TwoWire& w) {
  w.beginTransmission(ADDRESS); w.write(CMD_SOFT_RESET);
  return w.endTransmission() == 0;   // sensor ready again within 1 ms [G]
}
inline Reading read(TwoWire& w) {
  w.beginTransmission(ADDRESS); w.write(CMD_MEASURE_HIGH);
  if (w.endTransmission() != 0) return invalidReading();
  delay(MEASURE_WAIT_MS);
  uint8_t f[FRAME_BYTES];
  for (uint8_t attempt = 0; attempt < READ_RETRIES; ++attempt) {
    if (w.requestFrom((int)ADDRESS, (int)FRAME_BYTES) == (int)FRAME_BYTES) {
      for (size_t i = 0; i < FRAME_BYTES; ++i) f[i] = (uint8_t)w.read();
      return decode(f);
    }
    delay(RETRY_DELAY_MS);
  }
  return invalidReading();
}
}  // namespace sht40
#endif
