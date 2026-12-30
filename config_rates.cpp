#include <fstream>
#include <iostream>
#include <map>
#include <string>
int main() {
    std::ifstream in{"rates.cfg"};
    if (!in) { std::cerr << "rates.cfg not found\n"; return 1; }
    std::map<std::string, long long> rate;
    std::string key; long long value;
    while (in >> key >> value)
        if (value > 0) rate[key] = value;
    for (const auto& [k, v] : rate) std::cout << k << " = " << v << " paise\n";
}
