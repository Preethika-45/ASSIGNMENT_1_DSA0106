#include <chrono>
#include <climits>
#include "../include/parking.hpp"
template <class T> double nsPerAdd(T step) {
    volatile T total = 0;
    const int N = 100000000;
    auto a = std::chrono::steady_clock::now();
    for (int i = 0; i < N; ++i) total = total + step;
    auto b = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::nano>(b - a).count() / N;
}
int main() {
    std::cout << std::fixed;
    for (long long n : {2000LL, 100000LL, 1500000LL}) {
        long long p = 0, q = 0; double d = 0, e = 0; float f = 0;
        for (long long i = 0; i < n; ++i) {
            ParkingSession s{static_cast<Vehicle>(i % 3), static_cast<int>(i % 24),
                             static_cast<int>(1 + i % 240)};
            long long x = fee(s);
            p += x; d += x / 100.0; f += static_cast<float>(x / 100.0);
            q += 10; e += 0.10;            // Rs 0.10 is not exact in binary
        }
        std::cout << "n=" << n << "\n  paise  = " << rupees(p)
                  << std::setprecision(6) << "\n  double = " << d
                  << "\n  float  = " << f
                  << std::setprecision(10) << "\n  0.10 x n: double = " << e
                  << "  exact = " << rupees(q)
                  << "\n  fits in int (paise)? " << (p <= INT_MAX ? "yes" : "NO") << '\n';
    }
    std::cout << std::setprecision(2) << "ns/add int=" << nsPerAdd<int>(1)
              << " long long=" << nsPerAdd<long long>(1)
              << " double=" << nsPerAdd<double>(0.1) << '\n';
}
