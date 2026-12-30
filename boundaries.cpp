#include "../include/parking.hpp"
int main() {
    ParkingSession day[] = {{Vehicle::Car, 11, 60}, {Vehicle::Car, 21, 60}};
    for (const auto& s : day)
        std::cout << "Entry " << s.entryHour << ":00 peak=" << std::boolalpha
                  << isPeak(s.entryHour) << " fee " << rupees(fee(s)) << '\n';
}
