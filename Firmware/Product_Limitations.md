# Product limitations — Revision 4

**Status:** design candidate; no physical test performed.

**Origin:** these limitations were first defined for Revision 3. Entries PL-2 and PL-4 have been updated for the Revision 4 protection design.

## PL-1 Wi-Fi and Bluetooth are disabled
**How it is enforced:**
- `config.h` defines `RADIO_ENABLED 0`.
- `fan_controller.ino` stops the build (`#error`) if the value is changed.
- Do not call `WiFi.begin()`, `esp_wifi_*` or `BLEDevice::init()`, and do not enable the radio in any other way.

**Reasons:**
- The 5 V converter (TMR 3-2411WI, 600 mA) has no documented derating curve.
- The no-radio load is about 194 mA at 55 °C (32 %) [C]. A Wi-Fi transmit peak would add roughly 0.3 A.
- The board has not been reviewed for radio operation.

**Consequences:**
- No wireless control and no OTA update.
- Programming only through the DevKit USB.

Lifting this limitation needs a new design review. A candidate is the TMR 6-2411WI; its derating, footprint and fuse are not yet verified.

## PL-2 Reverse polarity (updated for Rev 4)
**Design result:** a reversed supply of ≤ 27.6 V causes no current path to the fan.
- D7 is bidirectional and does not conduct.
- D5 blocks the converter, so the relay stays released.
- If the relay is still closed during a hot reversal, D8 and the eFuse U4 block.

**Open:**
- Bench test C2 has not been performed.
- The fan's own reverse-voltage tolerance is not published.

## PL-3 The sensor reads local board air
The SHT40 sits inside the enclosure near the converter and the relay coil, so its reading is not the outside ambient. Sensirion ranges:

| Range | Temperature | Humidity |
|---|---|---|
| Operating | −40…125 °C | 0…100 %RH |
| Recommended normal | 5…60 °C | 20…80 %RH |

The proposed maximum ambient is 55 °C.

## PL-4 Surge immunity (updated for Rev 4)
**Fitted protection:** D7 (SMBJ30CA) clamps fast transients (10/1000 µs class).
- It is **not** rated for overvoltages of about 10 ms or longer above 33 V. The supply must exclude them (REQ-18: supply OVP ≤ 30 V).
- The eFuse disconnects the fan from slow overvoltage above 28.16–29.81 V. Its cut-off time for fast surges is not guaranteed.

**Not claimed:** no surge or EFT immunity level has been tested.

## PL-5 Ambient rating
The 55 °C maximum ambient is a proposed design condition. It is not a proven rating for the relay coil, the converter or D8.
