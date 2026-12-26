#include "String.h"
#include <iostream>
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");

    String a("Hello"), b("World");

    std::cout << "a=" << a << " b=" << b << '\n';
    std::cout << "a+b=" << a + b << '\n';
    std::cout << "a*2=" << a * 2 << '\n';
    std::cout << "size=" << a.get_size() << " len=" << a.get_length() << '\n';

    a += b;
    std::cout << "a+=b -> " << a << '\n';

    a.push_back('!');
    a.pop_back();
    a.reverse();
    std::cout << "reverse -> " << a << '\n';

    a.insert(0, ">> ");
    std::cout << "insert -> " << a << '\n';

    a.erase(0, 3);
    std::cout << "erase -> " << a << '\n';

    a.replace(0, 5, "Hi");
    std::cout << "replace -> " << a << '\n';

    std::cout << "substr=" << a.substr(0, 2) << '\n';
    std::cout << "find(lo)=" << a.find("lo") << '\n';
    std::cout << "compare=" << a.compare(b) << '\n';
    std::cout << "a<b: " << (a < b) << " a==b: " << (a == b) << '\n';

    String c = a;
    std::cout << "c=" << c << '\n';

    String d(std::move(c));
    std::cout << "d(move)=" << d << '\n';

    std::cin >> d;
    std::cout << "d=" << d << '\n';

    std::cout << "counter=" << String::get_counter() << '\n';

    try {
        String e("abc");
        e.at(10);
    }
    catch (const char* msg) {
        std::cout << "Îøèáêà: " << msg << '\n';
    }

    return 0;
}