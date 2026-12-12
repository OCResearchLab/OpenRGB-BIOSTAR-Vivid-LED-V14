# Vivid LED V14 — observed channel A protocol
SMBus 7-bit address 0x58 (8-bit write address 0xB0).
Tested host AMD 1022:790B subsystem 1565:370D, PawnIO SMBus PIIX4 0.
| Register | Transport | Meaning |
| --- | --- | --- |
| 03 | Read Byte Data | MCU family ID 14h |
| 97 | Byte Data | Bit 7 enable, preserve other bits |
| A4 | Byte Data | Effect 81–89h |
| A5 | Byte Data | Red |
| A6 | Word Data | Green low byte, blue high byte |
| A8 | Byte Data | Brightness 0–255 |
| A9 | Byte Data | Speed 1 fastest, 255 slowest |
Effects 81 Meteor, 82 Lightning, 83 Wave, 84 Starry Sky, 85 Rainbow, 86 Aurora, 87 Breathe, 88 Shine, 89 Static.
A7 byte access was inconsistent; use A6 Word Data. During Rainbow changes to color or brightness caused a brief restart; speed change did not. No proven per-pixel streaming, frame interpolation or firmware access. AA–AF experimental second block not exposed; no physical independent output confirmed. Do not write unknown registers. Register reads returning zero or FF do not establish support. Physical MCU identification from third-party review is not independently verified.
