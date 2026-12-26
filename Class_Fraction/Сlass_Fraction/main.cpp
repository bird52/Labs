#include "Fraction.h"
#include <iostream>
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        Fraction a(3, 4), b(5, 6);

        std::cout << "a=" << a << " b=" << b << '\n';
        std::cout << "a+b=" << a + b << '\n';
        std::cout << "a-b=" << a - b << '\n';
        std::cout << "a*b=" << a * b << '\n';
        std::cout << "a/b=" << a / b << '\n';
        std::cout << "2+a=" << 2 + a << '\n';
        std::cout << "-a=" << -a << '\n';
        std::cout << "to_double(a)=" << a.to_double() << '\n';

        a += b;
        std::cout << "a+=b -> " << a << '\n';

        Fraction c(1, 2);
        std::cout << "++c=" << ++c << " c++=" << c++ << " c=" << c << '\n';

        std::cout << "a<b: " << (a < b) << " a==b: " << (a == b) << '\n';

        Fraction d;
        std::cout << "¬ведите num/den: ";
        std::cin >> d;
        std::cout << "d=" << d << '\n';

        Fraction x(1, 0);
    }
    catch (const char* e) {
        std::cout << "ќшибка: " << e << '\n';
    }

    return 0;
}