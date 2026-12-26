#pragma once
#include<iosfwd>
class Equation
{protected:
	//kx+b
	//ax^2+bx+c
	const int id;
	static int next_id;
public: 
	Equation();
	Equation(const Equation& other);
	virtual ~Equation() = default;
	int get_id() const noexcept;
	virtual void print(std::ostream&) = 0;
	virtual void solve(std::ostream&) = 0;

};

