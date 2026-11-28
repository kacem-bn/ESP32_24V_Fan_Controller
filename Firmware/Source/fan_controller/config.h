// config.h -- ESP32 24 V Fan Controller, Revision 3 candidate (SensorB: SHT40 on I2C replaces the DHT11)
// All values below are PROVISIONAL unless marked VERIFIED. Nothing here has been run on hardware.
#pragma once

// ---------------------------------------------------------------------------------------
// PRODUCT LIMITATION PL-1 (Wi-Fi/Bluetooth DISABLED in Rev 3, see 03_Firmware/PRODUCT_LIMITATIONS.md):
// POWER-BUDGET RESTRICTION (added 2026-11-25 electrical review, see
// 04_Calculations/Rev3_Electrical_Design_Review_2026-11-25.md section 2):
// The Rev 3 5 V converter (Traco TMR 3-2411WI, 600 mA) is NOT approved for Wi-Fi or Bluetooth.
// Estimated load at the converter with the radio TX peak is 82-89 % of 600 mA up to 71 C and above
// the assumed derated capacity at 85 C [C/A, NOT VERIFIED on hardware]. Do NOT call WiFi.begin(),
// BLEDevice::init() or any other radio API in this firmware. Enabling the radio requires a decision
// (E) and a higher-capacity converter (e.g. TMR 6-2411WI after datasheet/footprint checks).
// ---------------------------------------------------------------------------------------
#define RADIO_ENABLED 0   // must stay 0 in Rev 3; the sketch refuses to build if it is changed

// ---------------------------------------------------------------------------------------
// GPIO ASSIGNMENT (SensorB, 2026-11-25)
//   RELAY_DRV net : U1 pin 10 = "DAC_2/ADC2_CH9/GPIO26" -> R1 100 ohm -> Q1 gate (Si2302CDS,
//                   100 kohm gate pull-down R2 to GND). HIGH = MOSFET on = relay coil energised.
//   I2C_SDA net   : U1 pin 33 = "GPIO21" -> U2 pin 1 (SHT40 SDA) + R4 4.7 kohm pull-up to 3V3.
//   I2C_SCL net   : U1 pin 36 = "GPIO22" -> U2 pin 2 (SHT40 SCL) + R5 4.7 kohm pull-up to 3V3.
//   UART0 TXD0 / RXD0 go to service header J4 through R7/R8 (1 kohm); EN / IO0 go to J4 directly (GPIO1, GPIO3,
//   CHIP_PU, GPIO0). Upload through the DevKit USB connector (see fan_controller.ino header).
// STATUS OF THE EVIDENCE: pins 33 = GPIO21, 36 = GPIO22 and 10 = GPIO26 are VERIFIED against the symbol
// EC_ESP32_FAN:ESP32-DEVKITC; since 2026-11-26 the compiled schematic 02_KiCad_Rev3/ESP32_24V_Fan_Controller_Rev3.kicad_sch
// carries the nets I2C_SDA (U1.33), I2C_SCL (U1.36) and RELAY_DRV (U1.10), checked against KiCad's own netlist export
// (05_Test_Reports/Rev3_Schematic_Verification_2026-11-26.txt), ERC 0 errors / 0 warnings.
// GPIO27 is no longer used. Neither GPIO21, GPIO22 nor GPIO26 is a strapping pin (strapping: GPIO0, 2, 5, 12, 15).
// ---------------------------------------------------------------------------------------
#define PIN_RELAY_DRV   26
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define I2C_CLOCK_HZ    100000UL  // ASSUMPTION [A]: 100 kHz; the 4.7 kohm pull-ups are sized for it, not for 400 kHz

// Relay polarity: the driver is an N-MOSFET low-side switch, so HIGH energises the coil.
#define RELAY_ACTIVE_LEVEL  HIGH

// ---------------------------------------------------------------------------------------
// CONTROL PARAMETERS -- provisional (project brief section 4: "not confirmed requirements")
// ---------------------------------------------------------------------------------------
#define T_ON_C                  30.0f     // fan ON at or above (brief starter value)
#define T_OFF_C                 28.0f     // fan OFF at or below (brief starter value)

// SHT40 sampling: one high-precision measurement per period (about 8.3 ms max conversion [G]); the
// sketch enforces >= MIN_SAMPLE_INTERVAL_MS. The datasheet text read gives no minimum period [A].
#define SAMPLE_INTERVAL_MS      5000UL
#define MIN_SAMPLE_INTERVAL_MS  1000UL

// Minimum time between two ordinary relay state changes. 10 s is derived from the generic
// Littelfuse pulse-withstand note (10 s minimum interval between inrush pulses) used for the
// PROVISIONAL fuse criterion; it also limits contact wear. Fail-safe OFF is never delayed.
#define MIN_SWITCH_INTERVAL_MS  10000UL

// Fault handling
#define MAX_CONSEC_FAILURES     3         // failed reads in a row before fault + fan OFF
#define STALE_MS                15000UL   // last valid reading older than this -> fault + fan OFF

// Plausibility window = SHT40 OPERATING range [G, datasheet v7.3]: -40..125 C, 0..100 %RH. This is NOT the
// recommended normal range (5..60 C, 20..80 %RH): readings outside that range are still used for control.
// Readings outside the operating window are rejected as RANGE faults. RH is cropped to 0..100 by the driver, so the
// RH window cannot trigger. The 55 C design ambient is a PROPOSAL (PL-5), not a guarantee.
#define T_MIN_VALID_C           -40.0f
#define T_MAX_VALID_C           125.0f
#define H_MIN_VALID             0.0f
#define H_MAX_VALID             100.0f

#define SERIAL_BAUD             115200
