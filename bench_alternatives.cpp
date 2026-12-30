#include <array>
#include <chrono>
#include <sstream>
#include <string>
#include "../include/parking.hpp"
template <class F> double ns(int n, F f) {
    volatile long long sink = 0;
    auto a = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) sink = sink + f(i);
    auto b = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::nano>(b - a).count() / n;
}
int main() {
    std::array<bool, 24> peak{};
    for (int h = 0; h < 24; ++h) peak[h] = isPeak(h);
    const int N = 100000000, M = 1000000;
    std::cout << "peak: compare " << ns(N, [](int i) { return isPeak(i % 24); })
              << " ns, table " << ns(N, [&](int i) { return peak[i % 24]; }) << " ns\n";
    std::cout << "rate: switch " << ns(N, [](int i) {
                     switch (i % 3) { case 0: return 1500; case 1: return 3000; default: return 6000; } })
              << " ns, array " << ns(N, [](int i) { return rules::RATE_PAISE[i % 3]; }) << " ns\n";
    std::cout << "parse: stream>> " << ns(M, [](int) { std::istringstream in{"150"}; int v = 0; in >> v; return v; })
              << " ns, stoi " << ns(M, [](int) { return std::stoi("150"); }) << " ns\n";
    std::cout << "sizeof Wallet=" << sizeof(Wallet) << " ParkingSession=" << sizeof(ParkingSession)
              << " Permit=" << sizeof(Permit) << " Vehicle=" << sizeof(Vehicle)
              << " peak table=" << sizeof(peak) << " rate table=" << sizeof(rules::RATE_PAISE) << '\n';
}
