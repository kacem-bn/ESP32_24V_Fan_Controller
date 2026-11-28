# Firmware verification — 2026-11-28 (repository copy)

**Scope:** compile and host-test the firmware sources as stored in this repository.

**Not in scope:** the firmware has **not** been run on an ESP32 or on the controller board.

## Sources (SHA-256)
```
9999fabea5aac59284e924ed9bbf062cb50fec4001026035ded5eef1e0043f43  Source/fan_controller/config.h
5404240d677ce6e5598d3e994e4f84ab8f31c7bf1f344dff37718e6b30450894  Source/fan_controller/fan_controller.ino
3effcf944e153a7b093979ef76defccf22ee9c6bb2f59897fdc149218464966b  Source/fan_controller/fan_logic.h
aa3f0f5b9e763c255e1ca091e0bbd3457e815eac672d1ef60cc0b3b128738b4d  Source/fan_controller/sensor_adapter.h
7d2abb14d9068bc63bd4c1c15301a50e3b50d31554f9567963e914d14ca2b54e  Source/fan_controller/sensor_sht40.h
```
These hashes are identical to those of the build recorded on 2026-11-26 ([`Firmware_Build_Record_2026-11-26.txt`](Firmware_Build_Record_2026-11-26.txt)).

## ESP32 build
| Item | Value |
|---|---|
| Tool | arduino-cli 1.5.1 |
| Core | esp32:esp32 3.3.10 |
| Board | FQBN `esp32:esp32:esp32` (ESP32 Dev Module) |
| Options | `--warnings all`, clean build |
| Result | **exit 0, 0 warnings** |
| Flash | 309 336 bytes (23 % of 1 310 720) |
| RAM | 23 540 bytes (7 % of 327 680) |

## Host unit tests
**Compiler and flags:** Apple clang 16.0.0, `-std=c++11 -Wall -Wextra -Werror`.

| Test | Checks | Failures | Exit code |
|---|---|---|---|
| `test_fan_logic` | 43 | 0 | 0 |
| `test_sht40` | 28 | 0 | 0 |
| `test_sensor_adapter` | 13 | 0 | 0 |
| **Total** | **84** | **0** | — |

## Pin cross-check against the Rev 4 netlist
The netlist was exported from `Hardware/KiCad/ESP32_24V_Fan_Controller_Rev4.kicad_sch`.

| `config.h` | Netlist | Match |
|---|---|---|
| `PIN_RELAY_DRV 26` | RELAY_DRV: U1 pin 10 (GPIO26), R1, TP5 | yes |
| `PIN_I2C_SDA 21` | I2C_SDA: U1 pin 33 (GPIO21), U2 pin 1, R4 | yes |
| `PIN_I2C_SCL 22` | I2C_SCL: U1 pin 36 (GPIO22), U2 pin 2, R5 | yes |

## Still to be verified on hardware
- **Relay safety:** relay state during boot, reset and flashing; watchdog reset behaviour (acceptance step 4, T7/T3).
- **Sensor:** SHT40 timing and read reliability, at least 99 % valid reads (step 17, T8/T10).
