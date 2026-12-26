#pragma once
#include <iosfwd>
class Point_2D
{
protected:
	double x;
	double y;
public:
	Point_2D(double x = 0, double y = 0 ) noexcept;
	Point_2D(const Point_2D& other);
	Point_2D& operator=(const Point_2D& other);
	virtual~Point_2D();
	Point_2D(Point_2D&& other) noexcept;
	Point_2D& operator=(Point_2D&& other)noexcept;
	Point_2D  operator+(const Point_2D& other) const noexcept;
	Point_2D& operator+=(const Point_2D& other)noexcept;
	friend std::ostream& operator<<(std::ostream &out, const Point_2D& point);
	virtual void print(std::ostream& out) const;
};


