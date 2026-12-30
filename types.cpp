#include <climits>
#include <iomanip>
#include <iostream>
int main() {
    std::cout << "sizeof int=" << sizeof(int) << " long long=" << sizeof(long long)
              << " double=" << sizeof(double) << " bool=" << sizeof(bool) << '\n';
    std::cout << "INT_MAX=" << INT_MAX << "\nLLONG_MAX=" << LLONG_MAX << '\n';
    double r = 0.29;
    std::cout << "static_cast<int>(0.29*100) = " << static_cast<int>(r * 100) << '\n';
    double sum = 0.0; long long paise = 0;
    for (int i = 0; i < 10; ++i) { sum += 0.10; paise += 10; }
    std::cout << std::setprecision(20) << "double 10 x 0.10 = " << sum
              << "\npaise  10 x 10   = " << paise << '\n';
}
