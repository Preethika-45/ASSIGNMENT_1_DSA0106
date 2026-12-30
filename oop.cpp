#include "../include/parking.hpp"
int main() {
    Wallet w{30000};
    w.deduct(11250);
    std::cout << "Balance: " << rupees(w.balance()) << '\n';
    bool ok = w.deduct(50000);
    std::cout << "Large fee accepted? " << std::boolalpha << ok << '\n';
    // w.balance_ = -500;                  // compile error: private member
    std::cout << "Balance: " << rupees(w.balance()) << '\n';
}
