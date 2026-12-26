#pragma once
#include "Point_2D.h"
class Point_3D :public Point_2D
{private:
	double z;
public:
	Point_3D(double x = 0, double y = 0, double z=0) noexcept;
	Point_3D(const Point_3D& other);
	Point_3D& operator=(const Point_3D& other);
	~Point_3D();
	Point_3D(Point_3D&& other) noexcept;
	Point_3D& operator=(Point_3D&& other)noexcept;
	Point_3D  operator+(const Point_3D& other) const noexcept;
	Point_3D& operator+=(const Point_3D& other)noexcept;
	friend std::ostream& operator<<(std::ostream& out, const Point_3D& point);
	 void print(std::ostream& out)const override;
};

