#include "Array.h"
#include <iostream>

int main() {
    try {

        setlocale(LC_ALL, "Russian");
        Array a(5);
        for (int i = 0; i < a.get_size(); ++i) a[i] = i * 10;

        std::cout << a << '\n';
        a.push_back(99);
        a.push_front(-5);
        std::cout << a << '\n';

        std::cout << "sum=" << a.sum() << " avg=" << a.average() << '\n';
        std::cout << "min=" << a.min() << " max=" << a.max() << '\n';

        a.reverse();
        a.fill(7);
        std::cout << a << '\n';

        Array b = a;
        b.erase(1);
        b.resize(8);
        std::cout << b << '\n';

        Array c(std::move(b));
        std::cout << c << '\n';

        Array* p = c.clone();
        delete p;

        std::cout << "counter=" << Array::get_counter() << '\n';

        Array bad(0);
    }
    catch (const char* e) {
        std::cout << "err: " << e << '\n';
    }

    return 0;
}