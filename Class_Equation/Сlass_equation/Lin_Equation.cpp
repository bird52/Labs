#include "Lin_Equation.h"

Lin_Equation::Lin_Equation(int k, int b):k(k),b(b){}

Lin_Equation::Lin_Equation(const Lin_Equation& other):k(other.k),b(other.b){}

Lin_Equation& Lin_Equation::operator=(const Lin_Equation& other)
{
	if (this != &other) {
		k = other.k;
		b = other.b;
	}
	return *this;
}

Lin_Equation::Lin_Equation(Lin_Equation&& other) noexcept:k(other.k), b(other.b) {
	other.k = 0;
	other.b = 0;
}


Lin_Equation& Lin_Equation::operator=(Lin_Equation&& other) noexcept{
if (this != &other) {
	k = other.k;
	b = other.b;
	other.k = 0;
	other.b = 0;
}
return *this;
}

int Lin_Equation::get_k() const noexcept { return k; }
int Lin_Equation::get_b() const noexcept { return b; }

void Lin_Equation::solve(std::ostream& out)
{
	if (k == 0 && b == 0) {
		out << "x=R";
	}
	else if (k == 0 && b != 0) {
		out << "no solve";
	}
	else if (k != 0 && b == 0) {
		out << "x=0";
	}
	else {
		out << "x=" << static_cast<double>(-b) / k;
	}
}

void Lin_Equation::print(std::ostream& out) {
	out << k << "x + " << b << " =0";
	if (k == 0 && b == 0) {
		out << "x = R";
	}
	else if (k == 0 && b != 0) {
		out << " no solve";
	}
	else {
		out<< " x = " << static_cast<float> (-b / k);
	}
}


