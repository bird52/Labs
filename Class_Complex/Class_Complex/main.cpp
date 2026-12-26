#include <iostream>
#include "Complex.h"
#include <iomanip>

int main() {

    try {

        Complex z1(2, 3), z2(4, -1);

        std::cout << "z1=" << z1 << "  z2=" << z2 << '\n';

        std::cout << "z1+z2=" << z1 + z2 << '\n';
        std::cout << "z1-z2=" << z1 - z2 << '\n';
        std::cout << "z1*z2=" << z1 * z2 << '\n';
        std::cout << "z1/z2=" << z1 / z2 << '\n';

        std::cout << "z1*3=" << z1 * 3.0 << '\n';
        std::cout << "5+z2=" << 5.0 + z2 << '\n';

        std::cout << "abs=" << z1.abs() << " arg=" << z1.arg() << '\n';
        std::cout << "conj=" << z1.conjugate() << " sq=" << z1.square() << '\n';
        std::cout << "pow3=" << z1.pow(3) << " sqrt=" << z1.sqrt() << '\n';

        z1 += z2;
        std::cout << "z1+=z2 -> " << z1 << '\n';
        ++z1;
        std::cout << "++z1 -> " << z1 << '\n';
        z1--;
        std::cout << "z1-- -> " << z1 << '\n';

        std::cout << "z1==z2: " << (z1 == z2) << '\n';

        Complex z;
        std::cout << "¬ведите re im: ";
        std::cin >> z;
        std::cout << "z=" << z << '\n';


    }
        catch (const char* msg) {
            std::cout << msg << '\n';
        }
        return 0;
   
}