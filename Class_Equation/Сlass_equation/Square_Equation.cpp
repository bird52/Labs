#include "Square_Equation.h"
#include<iostream>
Square_Equation::Square_Equation(int a, int b, int c)
{
	if (a == 0) {
		throw" a=0 ";
	}
	this->a = a;
	this->b = b;
	this->c = c;
}

Square_Equation::Square_Equation(const Square_Equation& other):
	a(other.a),b(other.b),c(other.c){}

Square_Equation& Square_Equation::operator=(const Square_Equation& other)
{
	if (this != &other) {
		a = other.a;
		b = other.b;
		c= other.c;
	}
	return *this;
}

Square_Equation::Square_Equation(Square_Equation&& other) noexcept:
	a(other.a), b(other.b), c(other.c){
	other.a = 0;
	other.b = 0;
	other.c = 0;
}

Square_Equation& Square_Equation::operator=(Square_Equation&& other) noexcept{
if (this != &other) {
	a = other.a;
	b = other.b;
	c = other.c;
	other.a = 0;
	other.b = 0;
	other.c = 0;
}
return *this;
}
int Square_Equation::get_a() const noexcept { return a; }
int Square_Equation::get_b() const noexcept { return b; }
int Square_Equation::get_c() const noexcept { return c; }

void Square_Equation::print(std::ostream& out)
{
	out << a << "x^2+ " << b << "x+ " << c << " =0";
	double dis = static_cast<double>(b) * b - 4.0 * a * c; 
if (dis < 0) {
		std::cout << " no solutions";
	}
else if (dis == 0) {
	out<<" x1=x2=" << static_cast<double>(-b) / (2.0 * a) << '\n';
}
else {
	out<< "x1= " << (static_cast<double>(-b) - std::sqrt(dis) / (2.0 * a)) << '\n';
	out << "x2= " << (static_cast<double>(-b) + std::sqrt(dis) / (2.0 * a)) << '\n';
}
}

void Square_Equation::solve(std::ostream& out)
{
	double dis = static_cast<double>(b) * b - 4.0 * a * c;
	if (dis < 0) {
		out << "no solutions";
	}
	else if (dis == 0) {
		out << "x1=x2=" << static_cast<double>(-b) / (2.0 * a);
	}
	else {
		double sd = std::sqrt(dis);
		out << "x1=" << (static_cast<double>(-b) - sd) / (2.0 * a)
			<< " x2=" << (static_cast<double>(-b) + sd) / (2.0 * a);
	}
}

