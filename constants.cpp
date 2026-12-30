#include "../include/parking.hpp"
int main() {
    const char* names[] = {"Two-wheeler", "Car", "Bus", "Electric"};
    for (int i = 0; i < rules::VEHICLE_TYPES; ++i)
        std::cout << names[i] << ": " << rupees(rules::RATE_PAISE[i]) << " per hour\n";
    std::cout << "Peak surcharge: " << rules::PEAK_SURCHARGE_PERCENT << "%\n"
              << "Minimum balance: " << rupees(rules::MIN_BALANCE_PAISE) << '\n';
}
