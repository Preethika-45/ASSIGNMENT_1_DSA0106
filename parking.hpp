#ifndef PARKING_HPP
#define PARKING_HPP
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

enum class Vehicle { Bike, Car, Bus, Electric };

namespace rules {
    // Every tariff value lives here and nowhere else (money in paise)
    constexpr long long RATE_PAISE[] = {1500, 3000, 6000, 2000};
    constexpr int VEHICLE_TYPES = 4;
    constexpr int PEAK_SURCHARGE_PERCENT = 25;
    constexpr int WEEKEND_DISCOUNT_PERCENT = 15;
    constexpr long long MIN_BALANCE_PAISE = 10000;
    constexpr int MINUTES_PER_HOUR = 60;
}

inline bool isPeak(int hour) {
    return (hour >= 9 && hour < 11) || (hour >= 18 && hour < 21);
}
inline int billableHours(int minutes) {            // part hour = full hour
    return (minutes + rules::MINUTES_PER_HOUR - 1) / rules::MINUTES_PER_HOUR;
}
inline std::string rupees(long long p) {
    std::ostringstream os;
    os << "Rs " << p / 100 << '.' << std::setw(2) << std::setfill('0') << p % 100;
    return os.str();
}

class Permit {
    int lot_, month_;                              // lot_ 0 means "no permit"
public:
    Permit(int lot = 0, int month = 0) : lot_{lot}, month_{month} {}
    bool covers(int lot, int month) const {
        return lot_ != 0 && lot_ == lot && month_ == month;
    }
};

struct ParkingSession {
    Vehicle type;
    int entryHour;                                 // 0..23
    int minutes;                                   // > 0
    bool weekend = false;
    int lot = 1;
    int month = 1;
};

inline long long fee(const ParkingSession& s, const Permit& permit = Permit{}) {
    if (permit.covers(s.lot, s.month)) return 0;
    long long base = rules::RATE_PAISE[static_cast<int>(s.type)] * billableHours(s.minutes);
    if (isPeak(s.entryHour))                       // surcharge: no weekend discount
        return base * (100 + rules::PEAK_SURCHARGE_PERCENT) / 100;
    if (s.weekend)
        return base * (100 - rules::WEEKEND_DISCOUNT_PERCENT) / 100;
    return base;
}

class Wallet {
    long long balance_;                            // invariant: never negative
public:
    explicit Wallet(long long opening = 0) : balance_{opening < 0 ? 0 : opening} {}
    long long balance() const { return balance_; }
    bool recharge(long long paise) {
        if (paise <= 0 || paise > LLONG_MAX - balance_) return false;
        balance_ += paise;
        return true;
    }
    bool canPay(long long f) const {
        if (f == 0) return true;                   // permit exit
        return f > 0 && balance_ - f >= rules::MIN_BALANCE_PAISE;
    }
    bool deduct(long long f) {
        if (!canPay(f)) return false;
        balance_ -= f;
        return true;
    }
};
#endif
