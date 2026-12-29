# 001 math log: how many bits does a sum need?

[Back to the exercise](README.md)

A record of the working from our discussion on 2026-12-28, wrong turns
included. The formulas and the final answers are yours; the tutor supplied the
checks. Your own explanation belongs in `NOTES.md`.

## The question

If you add x integers, how many bits are always enough for the exact total?

## Step 1: 1-bit values

First formula, correct for every whole x >= 1:

> bits = floor(log2 x) + 1

The largest sum is x itself (all ones), so this counts the bits needed to
write x.

## Step 2: extending the pattern, and where it broke

The guess for 2-bit values was floor(log2 x) + 2. It works at powers of two
and fails in between:

| x | Largest sum (3x) | Bits needed | Guess | |
|---|---|---|---|---|
| 1 | 3 | 2 | 2 | ok |
| 2 | 6 | 3 | 3 | ok |
| 3 | 9 | 4 | 3 | **too small** |
| 4 | 12 | 4 | 4 | ok |
| 5 | 15 | 4 | 4 | ok |
| 6 | 18 | 5 | 4 | **too small** |

The guess for 32-bit values used + 31. Trying x = 1 exposed the off-by-one:
a single 32-bit value needs 32 bits, not 31.

## Step 3: signed 32-bit values

> bits = ceil(log2 x) + 32

This is the exact minimum. The most extreme sum is x * (-2^31), and b signed
bits reach down to -2^(b-1). So x * 2^31 <= 2^(b-1), which gives
b >= 32 + log2 x, rounded up to a whole number of bits.

For unsigned values, the same form is always enough but not always the minimum.

## Step 4: how long is a 64-bit total safe?

Setting ceil(log2 x) + 32 <= 64 gives **x <= 2^32**.

- The first instinct was 2^31, because one more value can need all 64 bits.
  But needing all 64 is fine; needing a 65th is not.
- 2^32 copies of INT_MIN sum to exactly -2^63, the smallest `std::int64_t`.
  One more overflows.

## Step 5: 49.71 days

At 1,000 readings per second, 2^32 readings last
2^32 / 1,000 / 86,400 = **49.71 days**.

Windows 95 and 98 could hang after 49.7 days of continuous uptime, because a
32-bit unsigned count of milliseconds wrapped back to 0. There, the counter
always wraps. The 64-bit total overflows only if the readings are extreme.

## Lessons

- Find the most extreme case first, then count its bits.
- Test a formula at x = 1, and at a value that is not a power of two.
- Check the exact limit, then one step past it.
- For any counter or total, ask how fast it grows and when it runs out.

## Still open

1. Adding two ints, the excess past the limit always fits in another int. Is
   that also true for `checked_sub`?
2. A 32-bit unsigned millisecond timer wraps between reading `start` and
   reading `now`. Does `now - start` still give the elapsed time? When does it
   stop working?
3. In a chain such as (INT_MAX + 1) + (-1), what should the second step report?
