#include <iostream>
using namespace std;

tuple<int, bool> checked_add(int, int);
tuple<int, bool> checked_sub(int, int);
int print(tuple<int, bool>);

int main()
{
    print(checked_add(0, 0));
    print(checked_add(INT_MAX, 0));
    print(checked_add(INT_MAX, 1));
    print(checked_add(INT_MIN, 0));
    print(checked_add(INT_MIN, -1));
    print(checked_add(INT_MAX, INT_MIN));
    print(checked_add(1073741824, 1073741823));
    print(checked_add(1073741824, 1073741824));
    print(checked_add(-1073741824, -1073741824));
    print(checked_sub(0, INT_MIN));
    print(checked_sub(-1, INT_MIN));
    print(checked_sub(INT_MIN, 1));
    print(checked_sub(INT_MIN, INT_MIN));
    print(checked_sub(INT_MAX, -1));
    print(checked_sub(-1, INT_MAX));
    print(checked_sub(-2, INT_MAX));
    return 0;
}

tuple<int, bool> checked_add(int a, int b)
{
    // Given a, find the range of valid b such that a+b <= MAX (same for a+b >= MIN).
    // Step 1: a positive? // Step 2: a negative?
    // if a is positive, then we should find b <= MAX - a // if a < 0 --> b >= MIN - a
    if ((a >= 0 && b <= INT_MAX - a) || (a < 0 && b >= INT_MIN - a))
    {
        return make_tuple(a + b, false);
    }
    // Step 1b: a is positive, but b > MAX - a
    if (a >= 0)
    {
        return make_tuple(INT_MAX, true);
    }
    // else (2b -- a < 0, b < MIN - a)
    return make_tuple(INT_MIN, true);
}

tuple<int, bool> checked_sub(int a, int b)
{
    // MIN <= a-b <= MAX
    // b >= 0 : a >= MIN + b , b < 0 : a <= MAX + b
    if ((b >= 0 && a >= INT_MIN + b) || (b < 0 && a <= INT_MAX + b))
    {
        return make_tuple(a - b, false);
    }
    if (b >= 0)
    {
        return make_tuple(INT_MIN, true);
    }
    return make_tuple(INT_MAX, true);
}

int print(tuple<int, bool> t)
{
    // cout << "(" << get<0>(t) << ", " << (get<1>(t) ? "true" : "false") << ")\n";
    if (get<1>(t))
    {
        cout << "overflow\n";
        return 0;
    }
    cout << (get<0>(t) != INT_MAX && get<0>(t) != INT_MIN ? to_string(get<0>(t))
                                                          : (get<0>(t) == INT_MIN ? "INT_MIN" : "INT_MAX"))
         << "\n";
    return 0;
}