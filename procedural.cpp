#include <iostream>
constexpr long long MIN_BALANCE_PAISE = 10000;
long long balance = 30000;                 // global: any code can change it
bool canPay(long long f) { return balance - f >= MIN_BALANCE_PAISE; }
void deduct(long long f) { if (canPay(f)) balance -= f; }
int main() {
    deduct(11250);
    std::cout << "Balance (paise): " << balance << '\n';
    balance = -500;                        // nothing prevents this
    std::cout << "After stray write: " << balance << '\n';
}
