#include <iostream>
int main()
{
    int a = 17, b = 5;
    double c = a / b;
    double d = a / static_cast<double>(b);
    std::cout << c << ' ' << d << '\n';
    char ch = 'D' - 1;
    std::cout << ch << ' ' << ch + 2 << '\n';
    bool flag = -3;
    std::cout << flag << ' ' << std::boolalpha << flag << '\n';
    unsigned int u = 10;
    int s = -5;
    std::cout << (s < u ? "s < u" : "s >= u") << '\n';
}
