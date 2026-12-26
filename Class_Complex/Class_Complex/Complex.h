#ifndef COMPLEX_H
#define COMPLEX_H
#include<ostream>
#include <istream>
//c=a+ib
//z^n = r^n · (cos(n?) + i·sin(n?))
//w= КОРЕНЬr  *(cos(ф/2) + i?sin(ф/2)
class Complex {
private:
	double real;
	double imaginary;
public:
	//конструкторы
	Complex(double =0, double =0); //с параметрами (он же по умолчанию)
	//Complex();по умолчанию
	Complex(const Complex&);//копи
	~Complex()noexcept;//деструктор
	double get_real()const noexcept { return real; }
	double get_imaginary()const noexcept;
	
	void set_real(const double)noexcept;
	void set_imaginary(const double) noexcept;


	Complex conjugate() const noexcept;
	Complex& conjugate_inplace() noexcept;
	Complex square() const noexcept;

	double abs()const noexcept;
	double arg() const noexcept;

	Complex sqrt() const noexcept;
	Complex pow(int n) const;
	Complex& operator=(const Complex&);
	Complex  operator+(const Complex&)const noexcept;
	Complex operator+(const double)const noexcept;
	Complex& operator+=(const Complex&)noexcept;
	Complex& operator+=(const double)noexcept;


	Complex operator-(const Complex&)const noexcept;
	Complex operator-(const double)const noexcept;
	Complex& operator-=(const Complex&)noexcept;
	Complex& operator-=(const double)noexcept;

	Complex operator*(const Complex&)const noexcept;
	Complex operator*(const double)const noexcept;
	Complex& operator*=(const Complex&)noexcept;
	Complex& operator*=(const double)noexcept;

	Complex operator/(const Complex&)const ;
	Complex operator/(const double)const ;
	Complex& operator/=(const Complex&);
	Complex& operator/=(const double);

	Complex& operator++();
	Complex& operator--();
	Complex operator++(int);
	Complex operator--(int);

	friend Complex operator+(double, const Complex&) noexcept;
	friend Complex operator-(double, const Complex&) noexcept;
	friend Complex operator*(double, const Complex&) noexcept;
	friend Complex operator/(double, const Complex&) noexcept;
	friend bool operator==(const Complex& a, const Complex& b)noexcept;
	friend bool operator!=(const Complex& a, const Complex& b)  noexcept;
	friend std::istream& operator>>(std::istream&, Complex&);
	friend std::ostream& operator<<(std::ostream&, const Complex&);
};

#endif
