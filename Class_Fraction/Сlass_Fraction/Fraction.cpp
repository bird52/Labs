#include "Fraction.h"
#include <cstdlib>


int32_t my_gcd(int32_t a, int32_t b)
{
	a = std::abs(a);
	b = std::abs(b);
	while (b)
	{
		int32_t tmp = b;
		b = a % b;
		a = tmp;
	}
	return a;
}
void Fraction::reduce() noexcept
{
	if (denominator < 0)
	{
		numerator = -numerator;
		denominator = -denominator;
	}
	int32_t gcd = my_gcd(numerator, denominator);
	if (gcd > 1)
	{
		numerator /= gcd;
		denominator /= gcd;
	}
}

Fraction::Fraction(int32_t _numerator, int32_t _denominator)
{
	if (_denominator == 0) throw "на ноль делить очень-очень плохо";
	numerator = _numerator;
	denominator = _denominator;
	reduce();
}
Fraction::Fraction(const Fraction& rhs)
{
	this->denominator = rhs.denominator;
	this->numerator = rhs.numerator;
}
// деструктор
Fraction::~Fraction() {}

//гетеры
int32_t Fraction::get_numerator() const noexcept { return numerator; }
int32_t Fraction::get_denominator() const noexcept { return denominator; }

//сетеры
void Fraction::set_denominator(const int32_t new_denominator) {
	if (new_denominator == 0) throw "на ноль делить очень-очень плохо";
	denominator = new_denominator;
	reduce();
}
void Fraction::set_numerator(const int32_t new_numerator) noexcept {
	numerator = new_numerator;
	reduce();
}

double Fraction::to_double() const noexcept
{
	return static_cast<double>(numerator) / static_cast<double>(denominator);
}

Fraction& Fraction::operator=(const Fraction& rhs)
{
	if (this != &rhs)
	{
		this->denominator = rhs.denominator;
		this->numerator = rhs.numerator;
	}
	return *this;
}

Fraction& Fraction::operator+=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator + rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator+=(const int32_t rhs)
{
	numerator += rhs * denominator;
	reduce();
	return *this;
}
Fraction Fraction::operator+(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp += rhs;
	return temp;
}
Fraction Fraction::operator+(const int32_t rhs) const
{
	Fraction temp(*this);
	temp += rhs;
	return temp;
}

// a/b - c/d = (a*d - c*b) / (b*d)
Fraction& Fraction::operator-=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator - rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator-=(const int32_t rhs)
{
	numerator -= rhs * denominator;
	reduce();
	return *this;
}
Fraction Fraction::operator-(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp -= rhs;
	return temp;
}
Fraction Fraction::operator-(const int32_t rhs) const
{
	Fraction temp(*this);
	temp -= rhs;
	return temp;
}
Fraction Fraction::operator-() const
{
	Fraction temp(*this);
	temp.numerator = -temp.numerator;
	return temp;
}

// a/b * c/d = (a*c) / (b*d)
Fraction& Fraction::operator*=(const Fraction& rhs)
{
	numerator *= rhs.numerator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator*=(const int32_t rhs)
{
	numerator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator*(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp *= rhs;
	return temp;
}
Fraction Fraction::operator*(const int32_t rhs) const
{
	Fraction temp(*this);
	temp *= rhs;
	return temp;
}

// (a/b) / (c/d) = (a*d) / (b*c), c не  0
Fraction& Fraction::operator/=(const Fraction& rhs)
{
	if (rhs.numerator == 0) throw "на ноль делить очень-очень плохо";
	int32_t newNum = numerator * rhs.denominator;
	int32_t newDen = denominator * rhs.numerator;
	numerator = newNum;
	denominator = newDen;
	reduce(); 
	return *this;
}
Fraction& Fraction::operator/=(const int32_t rhs)
{
	if (rhs == 0) throw "на ноль делить очень-очень плохо";
	denominator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator/(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp /= rhs;
	return temp;
}
Fraction Fraction::operator/(const int32_t rhs) const
{
	Fraction temp(*this);
	temp /= rhs;
	return temp;
}

//префексные
Fraction& Fraction::operator++() {
	this->numerator += this->denominator;
	return *this;
}
Fraction& Fraction::operator--() {
	this->numerator -= this->denominator;
	return *this;
}
//постфикс
Fraction Fraction::operator++(int) {
	Fraction temp = (*this);
	++(*this);
	return temp;
}
Fraction Fraction::operator--(int) {
	Fraction temp = (*this);
	--(*this);
	return temp;
}

//друны
Fraction operator+(int32_t lhs, const Fraction& rhs)
{
	Fraction temp(rhs);
	temp += lhs;
	return temp;
}
Fraction operator-(int32_t lhs, const Fraction& rhs)
{
	Fraction temp(lhs); // lhs превращается в lhs / 1
	temp -= rhs;
	return temp;
}
Fraction operator*(int32_t lhs, const Fraction& rhs)
{
	return rhs * lhs;
}
Fraction operator/(int32_t lhs, const Fraction& rhs)
{
	Fraction temp(lhs);
	temp /= rhs; 
	return temp;
}


bool operator==(const Fraction& a, const Fraction& b) noexcept
{
	return a.numerator == b.numerator && a.denominator == b.denominator;
}
bool operator!=(const Fraction& a, const Fraction& b) noexcept
{
	return !(a == b);
}
// a/b < c/d  <=>  a*d < c*b 
bool operator<(const Fraction& a, const Fraction& b) noexcept
{
	return static_cast<int64_t>(a.numerator) * b.denominator
		< static_cast<int64_t>(b.numerator) * a.denominator;
}
bool operator>(const Fraction& a, const Fraction& b) noexcept
{
	return b < a;
}
bool operator<=(const Fraction& a, const Fraction& b) noexcept
{
	return !(b < a);
}
bool operator>=(const Fraction& a, const Fraction& b) noexcept
{
	return !(a < b);
}

std::istream& operator>>(std::istream& in, Fraction& fract)
{
	int32_t num;      
	int32_t den;    
	char slash;       

	in >> num >> slash >> den;   

	if (slash != '/' || den == 0)  

		throw "на ноль делить очень-очень плохо"; 

	fract.numerator = num;                
	fract.denominator = den;
	fract.reduce();                         
	return in;
}
std::ostream& operator<<(std::ostream& out, const Fraction& rhs)
{
	out << rhs.numerator << " / " << rhs.denominator;
	return out;
}