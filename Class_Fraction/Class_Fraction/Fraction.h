#ifndef FRACTION_H
#define FRACTION_H
#include <ostream>
#include <istream>
#include <cstdint>
class Fraction
{
private:
	int32_t numerator;
	int32_t denominator;
	void reduce() noexcept;
public:
	//конструкторы
	Fraction(int32_t = 0, int32_t = 1); //конструктор с параметрами 
	Fraction(const Fraction&); //конструктор копирования
	~Fraction() noexcept; //деструктор

	int32_t get_numerator() const noexcept;
	int32_t get_denominator() const noexcept;

	void set_denominator(const int32_t);
	void set_numerator(const int32_t) noexcept;

	double to_double() const noexcept;

	Fraction& operator= (const Fraction&);

	Fraction& operator+= (const Fraction&);
	Fraction& operator+= (const int32_t);
	Fraction& operator-= (const Fraction&);
	Fraction& operator-= (const int32_t);
	Fraction& operator*= (const Fraction&);
	Fraction& operator*= (const int32_t);

	Fraction& operator/= (const Fraction&);
	Fraction& operator/= (const int32_t);

	Fraction operator+ (const Fraction&) const;
	Fraction operator+ (const int32_t) const;
	Fraction operator- (const Fraction&) const;
	Fraction operator- (const int32_t) const;
	Fraction operator* (const Fraction&) const;
	Fraction operator* (const int32_t) const;
	Fraction operator/ (const Fraction&) const;
	Fraction operator/ (const int32_t) const;

	Fraction operator-() const; // без &, возвращаем новый объект

	// Префиксные ++/-- возвращают ссылку (тот же объект).
	Fraction& operator++();
	Fraction& operator--();

	// Постфиксные ++/-- возвращают копию ДО изменения,
	Fraction operator++(int);
	Fraction operator--(int);

	//друны
	friend Fraction operator+(int32_t, const Fraction&);
	friend Fraction operator-(int32_t, const Fraction&);
	friend Fraction operator*(int32_t, const Fraction&);
	friend Fraction operator/(int32_t, const Fraction&);

	friend bool operator==(const Fraction&, const Fraction&) noexcept;
	friend bool operator!=(const Fraction&, const Fraction&) noexcept;
	friend bool operator<(const Fraction&, const Fraction&) noexcept;
	friend bool operator>(const Fraction&, const Fraction&) noexcept;
	friend bool operator<=(const Fraction&, const Fraction&) noexcept;
	friend bool operator>=(const Fraction&, const Fraction&) noexcept;

	friend std::istream& operator>>(std::istream&, Fraction&);
	friend std::ostream& operator<<(std::ostream&, const Fraction&);
};

#endif