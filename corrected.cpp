#include <iostream>
int main() {
    int a{17}, b{5};
    double c{static_cast<double>(a) / b};
    std::cout << c << '\n';
    char ch{'D' - 1};
    std::cout << ch << ' ' << static_cast<char>(ch + 2) << '\n';
    int raw{-3};
    bool flag{raw != 0};
    std::cout << std::boolalpha << flag << '\n';
    unsigned int u{10};
    int s{-5};
    bool less = s < 0 || static_cast<unsigned int>(s) < u;
    std::cout << (less ? "s < u" : "s >= u") << '\n';
}
