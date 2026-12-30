#include <limits>
#include "../include/parking.hpp"

// Reads an integer in [lo, hi]; returns false only at end of input
bool readInt(const char* prompt, int lo, int hi, int& out) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> out) {
            bool clean = std::cin.peek() == '\n' || std::cin.peek() == EOF;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (clean && out >= lo && out <= hi) return true;
        } else {
            if (std::cin.eof()) return false;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "  Invalid input, enter " << lo << " to " << hi << '\n';
    }
}
int main() {
    Wallet wallet{50000};
    const char* names[] = {"Two-wheeler", "Car", "Bus", "Electric"};
    int type, hour, mins;
    while (readInt("\nType (0 exit,1 bike,2 car,3 bus,4 EV): ", 0, 4, type) && type != 0) {
        if (!readInt("Entry hour (0-23): ", 0, 23, hour)) break;
        if (!readInt("Minutes parked (1-1440): ", 1, 1440, mins)) break;
        ParkingSession s{static_cast<Vehicle>(type - 1), hour, mins};
        long long f = fee(s);
        bool ok = wallet.deduct(f);
        std::cout << "\n----- PARKING REPORT -----\n" << std::left
                  << std::setw(10) << "Vehicle" << names[type - 1] << '\n'
                  << std::setw(10) << "Hours"   << billableHours(mins) << '\n'
                  << std::setw(10) << "Fee"     << rupees(f) << '\n'
                  << std::setw(10) << "Status"  << (ok ? "PAID" : "DENIED (low balance)") << '\n'
                  << std::setw(10) << "Balance" << rupees(wallet.balance()) << '\n';
    }
}
