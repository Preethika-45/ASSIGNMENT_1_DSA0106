#include "../include/parking.hpp"
int main() {
    Wallet wallet{30000};                          // Rs 300
    ParkingSession s{Vehicle::Car, 9, 150};        // entry 9 AM, 150 minutes
    long long f = fee(s);
    std::cout << "Hours billed: " << billableHours(s.minutes) << '\n'
              << "Fee: " << rupees(f) << '\n';
    std::cout << "Exit: " << (wallet.deduct(f) ? "allowed" : "denied") << '\n';
    std::cout << "Balance: " << rupees(wallet.balance()) << '\n';
}
