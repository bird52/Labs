#include "Point_2D.h"
#include <ostream>
Point_2D::Point_2D(double x, double y)noexcept:x(x),y(y){}

Point_2D::Point_2D(const Point_2D& other):x(other.x),y(other.y){}

Point_2D& Point_2D::operator=(const Point_2D& other)
{
	if (this != &other) {
		this->x = other.x;
		this->y = other.y;
	}
	return *this;
}

Point_2D::~Point_2D(){}

Point_2D::Point_2D(Point_2D&& other) noexcept :x(other.x), y(other.y) {
	other.x = 0;
	other.y = 0;
}

Point_2D& Point_2D::operator=(Point_2D&& other) noexcept
{
	if (this != &other) {
		x = other.x;
		y = other.y;
		other.x = 0; 
		other.y = 0;
	}
	return *this;
}

Point_2D Point_2D::operator+(const Point_2D& other) const noexcept
{  
	return Point_2D(x+other.x,y+other.y);
}

Point_2D& Point_2D::operator+=(const Point_2D& other) noexcept
{
	x += other.x;
	y += other.y;
	return *this;
}

void Point_2D::print(std::ostream& out) const
{
	out << *this;
}

std::ostream& operator<<(std::ostream& out, const Point_2D& point)
{
	out << "(" << point.x << "," << point.y << ")";
	return out;
}


