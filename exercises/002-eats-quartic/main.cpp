// f(R) = R⁴⁻ᵏ + AR + B
#include <iostream>
using namespace std;

double f(double);

const int k = 0;
const double A = 1;
const double B = -18;

int main()
{
    cout << f(2) << "\n";
    return 0;
}

double f(double R)
{
    return pow(R, 4 - k) + A * R + B;
}