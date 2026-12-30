#include "../include/parking.hpp"
int main() {
    auto show = [](const char* name, const ParkingSession& s, const Permit& p = Permit{}) {
        std::cout << std::left << std::setw(30) << name << rupees(fee(s, p)) << '\n';
    };
    show("EV weekday off-peak, 2 h",   {Vehicle::Electric, 12, 120});
    show("EV weekday peak, 2 h",       {Vehicle::Electric, 9, 120});
    show("Car weekend off-peak, 2 h",  {Vehicle::Car, 12, 120, true});
    show("Car weekend peak, 2 h",      {Vehicle::Car, 9, 120, true});
    show("Bike weekend off-peak, 1 h", {Vehicle::Bike, 12, 60, true});
    Permit permit{3, 1};
    show("Permit, chosen lot",         {Vehicle::Car, 9, 600, false, 3, 1}, permit);
    show("Permit, other lot",          {Vehicle::Car, 12, 60, false, 4, 1}, permit);
    show("Permit, next month",         {Vehicle::Car, 12, 60, false, 3, 2}, permit);
}
