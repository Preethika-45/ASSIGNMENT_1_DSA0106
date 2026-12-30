#include "../include/parking.hpp"
struct Case { const char* name; ParkingSession s; long long expected; };
int main() {
    const Case cases[] = {
        {"Bike off-peak 60m", {Vehicle::Bike, 12, 60}, 1500},
        {"Bike peak 60m",     {Vehicle::Bike, 9, 60}, 1875},
        {"Car off-peak 60m",  {Vehicle::Car, 12, 60}, 3000},
        {"Car peak 60m",      {Vehicle::Car, 18, 60}, 3750},
        {"Bus off-peak 60m",  {Vehicle::Bus, 12, 60}, 6000},
        {"Bus peak 60m",      {Vehicle::Bus, 19, 60}, 7500},
        {"Entry 9:00",        {Vehicle::Car, 9, 60}, 3750},
        {"Entry 11:00",       {Vehicle::Car, 11, 60}, 3000},
        {"Entry 18:00",       {Vehicle::Car, 18, 60}, 3750},
        {"Entry 21:00",       {Vehicle::Car, 21, 60}, 3000},
        {"60 minutes",        {Vehicle::Car, 12, 60}, 3000},
        {"61 minutes",        {Vehicle::Car, 12, 61}, 6000},
    };
    int pass = 0, total = 0;
    auto check = [&](const char* name, long long exp, long long got) {
        ++total; if (exp == got) ++pass;
        std::cout << std::left << std::setw(28) << name << "exp " << std::setw(7) << exp
                  << "got " << std::setw(7) << got << (exp == got ? "PASS" : "FAIL") << '\n';
    };
    for (const auto& c : cases) check(c.name, c.expected, fee(c.s));
    Wallet w{13000};
    check("Leaves exactly Rs 100", 1, w.deduct(3000));
    check("One paisa short", 0, Wallet{12999}.deduct(3000));
    check("Negative recharge rejected", 0, w.recharge(-500));
    // hand total: 30 + 112.50 + 120 + 18.75 + 60 = 341.25
    ParkingSession five[] = {{Vehicle::Bike, 12, 120}, {Vehicle::Car, 9, 180},
        {Vehicle::Bus, 14, 120}, {Vehicle::Bike, 20, 45}, {Vehicle::Car, 15, 61}};
    long long sum = 0;
    for (const auto& s : five) sum += fee(s);
    check("Five-session total", 34125, sum);
    std::cout << pass << '/' << total << " passed\n";
    return pass == total ? 0 : 1;
}
