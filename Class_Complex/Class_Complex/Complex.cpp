#include "Complex.h"
#include <istream>
#include <cmath>
Complex::Complex(double _real, double _imaginary) :real(_real), imaginary(_imaginary) {}
//могу так real=_real
Complex::Complex(const Complex& rhs) {
	real = rhs.real;
	imaginary = rhs.imaginary;
}
Complex::~Complex() {}
double Complex::get_imaginary() const noexcept { return imaginary; }

void Complex::set_real(const double new_real)noexcept {
	real = new_real;
}
void Complex::set_imaginary(const double new_imaginary)noexcept{
	imaginary = new_imaginary;
}
Complex Complex::conjugate() const noexcept {
	return Complex(real, -imaginary);
}
Complex& Complex::conjugate_inplace() noexcept {
	imaginary = -imaginary;
	return *this;
}
Complex Complex::square() const noexcept {
	return Complex(real * real - imaginary * imaginary,
		2.0 * real * imaginary);
}

double Complex::abs()const noexcept {
	 return std::sqrt(real * real + imaginary * imaginary);
}
// arg(z) = atan2(b, a), где z = a + bi
double Complex::arg() const noexcept {
	return std::atan2(imaginary, real);
}

Complex Complex::sqrt() const noexcept {

	if (real == 0.0 && imaginary == 0.0) return Complex(0.0, 0.0);
	double r = std::sqrt(abs());
	double phi = arg() / 2.0;
	return Complex(r * std::cos(phi), r * std::sin(phi));
	
}
Complex Complex::pow(int n) const {
	double r = abs();
	if (r == 0) {
		if (n > 0)  return Complex(0, 0);
		if (n == 0) return Complex(1, 0);
		throw "0";
	}
	double phi = arg();
	double rn = 1;
	for (int i = 0; i <std::abs(n); i++) rn *= r;
	if (n < 0) rn = 1 / rn;
	return Complex(rn * std::cos(n * phi), rn * std::sin(n * phi));
}

Complex& Complex::operator=(const Complex& rhs) {
	if (this != &rhs) {
		this->real = rhs.real;
		imaginary = rhs.imaginary;
	}
	return *this;
}
Complex Complex::operator+(const Complex& rhs)const noexcept {
	Complex temp(*this);
	temp.real += rhs.real;
	temp.imaginary += rhs.imaginary;
		return temp;
}
Complex Complex::operator+(const double rhs)const noexcept {
	return Complex(real + rhs, imaginary);
}
Complex& Complex::operator+=(const Complex& rhs)noexcept {
	real += rhs.real;
	imaginary += rhs.imaginary;
	return *this;
}
Complex& Complex::operator+=(const double rhs)noexcept {
	real += rhs;
	return *this;
}
Complex Complex::operator-(const Complex& rhs) const noexcept {
	return Complex(real - rhs.real, imaginary - rhs.imaginary);
}

Complex Complex::operator-(double rhs) const noexcept {
	return Complex(real - rhs, imaginary);
}
Complex& Complex::operator-=(const Complex& rhs)noexcept {
	real -= rhs.real;
	imaginary -= rhs.imaginary;
	return *this;
}
Complex& Complex::operator-=(const double rhs)noexcept {
	real -= rhs;
	return *this;
}

Complex Complex::operator*(const Complex& rhs)const noexcept {
	//(2+i3)(3+i4)=2*3+2*i4+i3*3+i3*i4=6+12(-1)
	return Complex(real * rhs.real - imaginary * rhs.imaginary,
		real * rhs.imaginary + imaginary * rhs.real);
 }
Complex Complex::operator*(const double rhs)const noexcept {
	return Complex(real * rhs, imaginary * rhs);
}
Complex& Complex::operator*=(const Complex& rhs) noexcept {
	double newReal = real * rhs.real - imaginary * rhs.imaginary;
	double newImag = real * rhs.imaginary + imaginary * rhs.real;
	real = newReal;
	imaginary = newImag;
	return *this;
}
Complex& Complex::operator*=(double rhs) noexcept {
	real *= rhs;
	imaginary *= rhs;
	return *this;
}

Complex Complex::operator/(const Complex& rhs) const {
	if (std::abs(rhs.real) < 0.00000001 && std::abs(rhs.imaginary) < 0.00001) throw "бяка";
	const double denom = rhs.real * rhs.real + rhs.imaginary * rhs.imaginary;
	return Complex((real * rhs.real + imaginary * rhs.imaginary) / denom,
		(imaginary * rhs.real - real * rhs.imaginary) / denom);
}
Complex Complex::operator/(double rhs) const  {
	return Complex(real /rhs, imaginary/rhs);
}

Complex& Complex::operator/=(const Complex & rhs) {
		double denom = rhs.real * rhs.real + rhs.imaginary * rhs.imaginary;
		double newReal = (real * rhs.real + imaginary * rhs.imaginary) / denom;
		double newImag = (imaginary * rhs.real - real * rhs.imaginary) / denom;
		real = newReal;
		imaginary = newImag;
		return *this;
		
	}
	

Complex& Complex::operator/=(double rhs)  {
	real /= rhs;
	imaginary /= rhs;
	return *this;
}

Complex& Complex::operator++() {
	++real;
	return *this;
}
Complex& Complex::operator--() {
	--real;
	return *this;
}
Complex Complex::operator++(int) {
	Complex temp = *this;
	++(*this);
	return temp;
}
Complex Complex::operator--(int) {
	Complex temp = *this;
	--(*this);
	return temp;
}

//друны
Complex operator+(double lhs, const Complex& rhs) noexcept {
	return rhs + lhs;
}
Complex operator-(double lhs, const Complex& rhs)noexcept {
	return Complex(lhs - rhs.real, -rhs.imaginary);
}
Complex operator*(double lhs, const Complex& rhs)noexcept {
	return rhs * lhs;
}
Complex operator/(double lhs, const Complex& rhs)noexcept {
	 double denom = rhs.real * rhs.real + rhs.imaginary * rhs.imaginary;
	return Complex(lhs * rhs.real / denom, -lhs * rhs.imaginary / denom);
}
bool operator==(const Complex& a, const Complex& b) noexcept {
	return a.real == b.real && a.imaginary == b.imaginary;
}
bool operator!=(const Complex& a, const Complex& b) noexcept {
	return !(a == b);
}

std::istream& operator>>(std::istream& in, Complex& rhs) {
    in >> rhs.real >> rhs.imaginary;
    return in;
}
std::ostream& operator<<(std::ostream& out, const Complex& rhs) {
	if(rhs.imaginary<0)out << rhs.real << "+" << "("<< rhs.imaginary<<")" << "i";
	else
	out << rhs.real << "+" << rhs.imaginary << "i";
	return out;
}
