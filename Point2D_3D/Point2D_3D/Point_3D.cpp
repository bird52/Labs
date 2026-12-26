#include "Point_3D.h"
#include <ostream> 

Point_3D::Point_3D(double x, double y, double z) noexcept:Point_2D(x,y),z(z){}

Point_3D::Point_3D(const Point_3D& other):Point_2D(other),z(other.z){}

Point_3D& Point_3D::operator=(const Point_3D& other)
{
	if (this != &other) {
		Point_2D::operator=(other);
		z=other.z;
	}
	return *this;
}

Point_3D::~Point_3D(){}

Point_3D::Point_3D(Point_3D&& other) noexcept
	: Point_2D(static_cast<Point_2D&&>(other)), z(other.z)
{
	other.z = 0;
}

Point_3D& Point_3D::operator=(Point_3D&& other) noexcept
{
	if (this != &other) {
		Point_2D::operator=(static_cast<Point_2D&&>(other));
		z = other.z;
		other.z = 0;
	}
	return *this;
}

Point_3D Point_3D::operator+(const Point_3D& other) const noexcept
{
	Point_3D temp(*this);
	return  temp += other;
}

Point_3D& Point_3D::operator+=(const Point_3D& other) noexcept
{
	Point_2D::operator+=(other);
	z += other.z;
	return *this;
}

std::ostream& operator<<(std::ostream& out, const Point_3D& rhs)
{
	out << static_cast<const Point_2D&>(rhs) << "\b ," << rhs.z << ')';
	return out;
}

void Point_3D::print(std::ostream& out)const
{
	out << *this;
}