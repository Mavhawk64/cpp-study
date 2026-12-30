# C++ Challenge: Binary Telemetry Decoder

**Objective:** Implement a decoder for a fictional astronomical observatory’s temperature sensor.

The sensor transmits packets containing exactly four bytes in big-endian byte order:

| Bytes | Field | Representation |
|---|---|---|
| 0–1 | Sequence number | Unsigned 16-bit integer |
| 2–3 | Temperature | Signed 16-bit two’s complement integer, in tenths of a °C |

## Requirements

- Accept a sequence of raw bytes.
- Reject packets whose length is not exactly four bytes.
- Decode and return the sequence number and temperature in degrees Celsius.
- Correctly handle negative temperatures and the full range of both fields.
- Produce the same results regardless of the host machine’s native byte order.

## Test cases

| Input (hexadecimal) | Sequence | Temperature |
|---|---|---|
| `00 2A 00 19` | 42 | 2.5°C |
| `00 2B FF F6` | 43 | −1.0°C |
| `FF FF 80 00` | 65535 | −3276.8°C |
| `00 00 7F FF` | 0 | 3276.7°C |
| `00 00 00 00` | 0 | 0.0°C |
| `00 2A 00` | Invalid | Invalid |

## Constraints

Use standard C++17 or C++20 without external libraries. Write the implementation yourself, including your own tests.

**Learning objectives:** Fixed-width integer types, signedness, bitwise operations, endianness and input validation.

## Bonus

Detect missing packets using consecutive sequence numbers, accounting for wraparound from 65535 to 0.
