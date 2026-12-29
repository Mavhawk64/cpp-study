# 001: Checked integer arithmetic

## Goal

Add and subtract signed integers so that overflow is always reported and never
happens. You will also build a program by hand, one compilation stage at a time.

In 1996, the first Ariane 5 flight was lost after a floating-point value was
converted to a 16-bit signed integer that could not hold it. The inquiry board's
report is public and worth reading.

## Background reading

- cppreference: "Arithmetic operators" (the overflow section), "Implicit
  conversions" (integral promotion), "Undefined behavior",
  `std::numeric_limits`
- Your compiler's documentation for `-Wall`, `-Wextra`, `-Wconversion`, and
  `-fsanitize=undefined`

## Math puzzle (on paper, before coding)

An n-bit two's complement integer ranges from -2^(n-1) to 2^(n-1) - 1. Choose
`a` and `b` independently and uniformly from that range.

1. What is the exact probability that `a + b` is not representable?
2. Does the answer depend on n?
3. Are overflow above the maximum and below the minimum equally likely? Explain
   any difference.

Check your formula with n = 8 against the exhaustive test below.

Follow-up from our discussion: [how many bits does a sum need?](MATH_LOG.md)

## Predictions

Write these down before running anything:

1. What will a program print if it adds 1 to the largest `std::int32_t`? Will
   the answer be the same at `-O0` and `-O2`? Is it required to be?
2. What is the type of `a + b` when both are `std::int8_t`?

## Requirements

| ID | Requirement |
|---|---|
| R1 | `checked_add` takes two `std::int32_t` values and reports either their exact sum or that it is not representable. |
| R2 | `checked_sub` does the same for the difference `a - b`. |
| R3 | A caller can tell overflow apart from every valid result, including 0 and -1. |
| R4 | No input causes undefined behavior. |
| R5 | The method does not use a wider integer type, floating point, or compiler overflow built-ins. It must still work if `std::int32_t` were the widest type available. |
| R6 | Both operations also exist for `std::int8_t`, using the same method. |

The return type is your choice. Be ready to defend it.

## Test specification

MAX is 2147483647 and MIN is -2147483648.

| ID | Operation | a | b | Expected |
|---|---|---|---|---|
| T1 | add | 0 | 0 | 0 |
| T2 | add | MAX | 0 | MAX |
| T3 | add | MAX | 1 | overflow |
| T4 | add | MIN | 0 | MIN |
| T5 | add | MIN | -1 | overflow |
| T6 | add | MAX | MIN | -1 |
| T7 | add | 1073741824 | 1073741823 | MAX |
| T8 | add | 1073741824 | 1073741824 | overflow |
| T9 | add | -1073741824 | -1073741824 | MIN |
| T10 | sub | 0 | MIN | overflow |
| T11 | sub | -1 | MIN | MAX |
| T12 | sub | MIN | 1 | overflow |
| T13 | sub | MIN | MIN | 0 |
| T14 | sub | MAX | -1 | overflow |
| T15 | sub | -1 | MAX | MIN |
| T16 | sub | -2 | MAX | overflow |

**Exhaustive test (T17):** run all 65,536 pairs of `std::int8_t` values through
both operations. The test itself may use wider types to find the true answer.
Check every result, and check these totals:

| Operation | Representable | Above maximum | Below minimum |
|---|---|---|---|
| add | 49,152 | 8,128 | 8,256 |
| sub | 49,152 | 8,256 | 8,128 |

A failing test must print the inputs, the expected result, and the actual
result, and the test program must exit with a nonzero status.

## Build by hand

Use the compiler directly, with no build system. Produce the output of each
stage separately: preprocessed source, assembly, object file, executable. For
each one, note what it contains and what is still missing.

Then build the tests at `-O0` and `-O2`, and with the undefined behavior
sanitizer.

## Questions for your notes

1. Why is it too late to check for overflow after doing the addition?
2. An `std::int8_t` version could pass T17 with a method that is wrong for
   `std::int32_t`. How?
3. Can `checked_sub(a, b)` be defined as `checked_add(a, -b)`? Which test
   settles it?
4. Unsigned arithmetic wraps by definition. Why doesn't switching to unsigned
   remove the problem?
5. If the sanitizer reports nothing, what have you shown, and what have you not
   shown?

## Stretch

- Add `checked_mul` under the same rules. For `std::int8_t`, expect 3,073
  representable products, 31,239 above the maximum, and 31,224 below the
  minimum.
- Convert `double` to `std::int16_t`, reporting any value that does not fit.
  First specify what should happen to fractions, NaN, and infinities.

## Definition of done

- [ ] Puzzle and predictions written down before coding
- [ ] R1 to R6 met, and each one traced to a test or a written argument
- [ ] T1 to T17 pass at `-O0` and `-O2`
- [ ] No warnings with `-Wall -Wextra -Wconversion`
- [ ] No undefined behavior sanitizer reports
- [ ] Questions answered in `NOTES.md`
