# Firmware — ESP32 fan controller (SHT40)

**Status:**
- **Compiled for the ESP32 and host-tested. NOT run on hardware.**
- The firmware was developed for the Revision 3 board and applies **unchanged** to Revision 4. Revision 4 changed only the 24 V fan branch, which the firmware does not see.
- The pin nets were re-verified against the Rev 4 netlist on 2026-11-28:
  - `RELAY_DRV` = U1 pin 10 = GPIO26;
  - `I2C_SDA` = U1 pin 33 = GPIO21;
  - `I2C_SCL` = U1 pin 36 = GPIO22.
- Source comments still say "Revision 3 candidate". The sources are kept byte-identical to the verified build.

## Files
| File | Purpose |
|---|---|
| `Source/fan_controller/fan_controller.ino` | Sketch: safe relay state first, I²C/SHT40 initialisation, loop watchdog, sampling, serial log |
| `Source/fan_controller/config.h` | **All configuration:** pins, thresholds, timing, fault limits, `RADIO_ENABLED 0` (the build fails otherwise) |
| `Source/fan_controller/fan_logic.h` | Pure control logic: hysteresis, minimum switching interval, fail-safe rules. Its `decode_dht11()` is unused; it is kept for the existing tests |
| `Source/fan_controller/sensor_sht40.h` | SHT40 driver: CRC-8 (polynomial 0x31, init 0xFF), frame decoding, Wire access |
| `Source/fan_controller/sensor_adapter.h` | Maps bus, CRC and out-of-range failures to fail-safe status values |
| `Tests/test_*.cpp` | Host unit tests (C++11, no hardware) |
| [`Product_Limitations.md`](Product_Limitations.md) | Product limitations that affect firmware use |

## Pin assignment
| Net | DevKit pin | GPIO | Note |
|---|---|---|---|
| RELAY_DRV (R1 100 Ω → Q1 gate; R2 100 kΩ pull-down) | U1.10 | GPIO26 | HIGH = relay ON |
| I2C_SDA (SHT40 pin 1; R4 4.7 kΩ pull-up) | U1.33 | GPIO21 | 100 kHz |
| I2C_SCL (SHT40 pin 2; R5 4.7 kΩ pull-up) | U1.36 | GPIO22 | |
| UART_TXD0 / UART_RXD0 (to J4 through R7 / R8, 1 kΩ) | U1.35 / U1.34 | GPIO1 / GPIO3 | Log monitor |
| EN, IO0 (J4 pins 4 and 5) | U1.2 / U1.25 | CHIP_PU / GPIO0 | |

None of GPIO21, GPIO22 or GPIO26 is a strapping pin (the strapping pins are GPIO0, 2, 5, 12 and 15).

## Behaviour
Thresholds are provisional engineering defaults, not requirements.
- **Start-up:** `setup()` drives GPIO26 LOW before anything else. The relay stays OFF until the first valid reading.
- **Sampling:** SHT40 high-repeatability measurement (command 0xFD, 10 ms wait ≥ 8.3 ms maximum conversion) every 5 s. Soft reset (0x94) at start.
- **Hysteresis:** fan ON at ≥ 30.0 °C, OFF at ≤ 28.0 °C.
- **Switching interval:** at least 10 s between ordinary relay changes. A fail-safe OFF is never delayed.
- **Sensor faults:**
  - A single failed read (bus error, CRC error, or a value outside −40…125 °C) is logged; control keeps the last valid reading.
  - **3 consecutive failures, or no valid reading for more than 15 s, force the relay OFF** with a fault code.
- **Loop watchdog** (`enableLoopWDT()`, core default 5 s, panic reset): a hung loop resets the chip. GPIO26 goes high-impedance and R2 turns the relay OFF.
- **Serial log:** CSV at 115200 baud: `ms,temp_C,hum_pct,sensor,fan,fault,deferred`.
- **Radio:** no Wi-Fi or Bluetooth (limitation PL-1).

## Building
**Requirements:**
- arduino-cli (or Arduino IDE 2);
- the **esp32 by Espressif** core;
- board **ESP32 Dev Module** (`esp32:esp32:esp32`).

The verified build used arduino-cli 1.5.1 with core 3.3.10.

```sh
arduino-cli core install esp32:esp32
arduino-cli compile --fqbn esp32:esp32:esp32 --warnings all Firmware/Source/fan_controller
```

**Host unit tests:**
```sh
cd Firmware/Tests
for t in test_fan_logic test_sht40 test_sensor_adapter; do
  c++ -std=c++11 -Wall -Wextra -Werror -I../Source/fan_controller "$t.cpp" -o "$t" && ./"$t"
done
```

**Verified result** (2026-11-28, this repository's copy):
- **ESP32 build:** exit 0, 0 warnings, 309 336 B flash (23 %), 23 540 B RAM (7 %).
- **Host tests:** 43 + 28 + 13 = 84 checks, 0 failures.

Record: [`../Test_Reports/Firmware/Firmware_Verification_2026-11-28.md`](../Test_Reports/Firmware/Firmware_Verification_2026-11-28.md).

## Flashing
1. **Upload through the DevKit's own micro-USB** (CP2102N with auto-reset).
   - An official DevKitC V4 has diode D3 from VBUS to the 5V net. With it, JP1 may stay fitted.
   - On a clone, or if D3 is not confirmed by a diode test, **remove JP1 first** (test T7). The board silkscreen carries the same rule.
2. **J4 is a service header, not the upload path.**
   - Pinout: 1 GND, 2 ESP32 TX (through R7 1 kΩ), 3 ESP32 RX (through R8 1 kΩ), 4 EN, 5 IO0. There is no VCC.
   - To read the log: connect a 3.3 V USB-UART adapter's RX to J4 pin 2 and GND to pin 1.
   - Do not drive J4 pin 3 while the DevKit USB is connected. R8 limits the contention current to 3.3 mA.

## Open items
- The SHT40 timing and the watchdog behaviour have not yet been confirmed on hardware (tests T8, T7/T3).
- The 30 / 28 °C thresholds and the 10 s interval are defaults, not requirements.
- The fan start-up current is unknown. The 10 s interval is the only inrush-related measure in firmware.
- U4's FLT and IMON outputs are on test points in the 24 V domain and are not read by the firmware.
- Not a safety-rated controller.
