#include "../include/parking.hpp"
int main() {
    for (int h : {8, 9, 10, 11, 17, 18, 20, 21})
        std::cout << h << ":00 -> " << (isPeak(h) ? "peak" : "off-peak") << '\n';
    for (int m : {1, 60, 61, 120, 121})
        std::cout << m << " min -> " << billableHours(m) << " h\n";
}
