#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
using namespace std;

// SafeInt is a struct which contains the value of 2 added ints.
// If an overflow occurs, the overflow flag will be triggered
// and the val will reflect that in the direction in which it overflowed.
// For example, adding 1 to INT_MAX would overflow and leave val at INT_MAX.
// In the other direction, it would imply an "underflow" where subtracting 1
// from INT_MIN would trigger the overflow=true and val=INT_MIN.
struct SafeInt
{
    int val;
    bool overflow;
};

SafeInt checked_add(int, int);
SafeInt checked_sub(int, int);

int main()
{
    assert(checked_add(0, 0).val == 0);
    assert(checked_add(INT_MAX, 0).val == INT_MAX);
    assert(checked_add(INT_MAX, 1).val == INT_MAX);
    assert(checked_add(INT_MIN, 0).val == INT_MIN);
    assert(checked_add(INT_MIN, -1).val == INT_MIN);
    assert(checked_add(INT_MAX, INT_MIN).val == -1);
    assert(checked_add(1073741824, 1073741823).val == INT_MAX);
    assert(checked_add(1073741824, 1073741824).val == INT_MAX);
    assert(checked_add(-1073741824, -1073741824).val == INT_MIN);
    assert(checked_sub(0, INT_MIN).val == INT_MAX);
    assert(checked_sub(-1, INT_MIN).val == INT_MAX);
    assert(checked_sub(INT_MIN, 1).val == INT_MIN);
    assert(checked_sub(INT_MIN, INT_MIN).val == 0);
    assert(checked_sub(INT_MAX, -1).val == INT_MAX);
    assert(checked_sub(-1, INT_MAX).val == INT_MIN);
    assert(checked_sub(-2, INT_MAX).val == INT_MIN);
    assert(checked_add(0, 0).overflow == false);
    assert(checked_add(INT_MAX, 0).overflow == false);
    assert(checked_add(INT_MAX, 1).overflow == true);
    assert(checked_add(INT_MIN, 0).overflow == false);
    assert(checked_add(INT_MIN, -1).overflow == true);
    assert(checked_add(INT_MAX, INT_MIN).overflow == false);
    assert(checked_add(1073741824, 1073741823).overflow == false);
    assert(checked_add(1073741824, 1073741824).overflow == true);
    assert(checked_add(-1073741824, -1073741824).overflow == false);
    assert(checked_sub(0, INT_MIN).overflow == true);
    assert(checked_sub(-1, INT_MIN).overflow == false);
    assert(checked_sub(INT_MIN, 1).overflow == true);
    assert(checked_sub(INT_MIN, INT_MIN).overflow == false);
    assert(checked_sub(INT_MAX, -1).overflow == true);
    assert(checked_sub(-1, INT_MAX).overflow == false);
    assert(checked_sub(-2, INT_MAX).overflow == true);
    return 0;
}

SafeInt checked_add(int a, int b)
{
    SafeInt output;
    // Given a, find the range of valid b such that a+b <= MAX (same for a+b >= MIN).
    // Step 1: a positive? // Step 2: a negative?
    // if a is positive, then we should find b <= MAX - a // if a < 0 --> b >= MIN - a
    if ((a >= 0 && b <= INT_MAX - a) || (a < 0 && b >= INT_MIN - a))
    {
        output.val = a + b;
        output.overflow = false;
        return output;
    }
    output.overflow = true;
    // Step 1b: a is positive, but b > MAX - a
    if (a >= 0)
    {
        output.val = INT_MAX;

        return output;
    }
    // else (2b -- a < 0, b < MIN - a)
    output.val = INT_MIN;
    return output;
}

SafeInt checked_sub(int a, int b)
{
    SafeInt output;
    // MIN <= a-b <= MAX
    // b >= 0 : a >= MIN + b , b < 0 : a <= MAX + b
    if ((b >= 0 && a >= INT_MIN + b) || (b < 0 && a <= INT_MAX + b))
    {
        output.val = a - b;
        output.overflow = false;
        return output;
    }
    output.overflow = true;
    if (b >= 0)
    {
        output.val = INT_MIN;
        return output;
    }
    output.val = INT_MAX;
    return output;
}