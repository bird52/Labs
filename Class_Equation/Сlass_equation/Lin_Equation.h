#pragma once
#include "Equation.h"
#include<iostream>
class Lin_Equation :public Equation
	//kx+b
{private:
	int k;
	int b;
public:
	Lin_Equation(int k = 0, int b = 0);
	Lin_Equation(const Lin_Equation& other);
	Lin_Equation& operator=(const Lin_Equation&);
	~Lin_Equation() = default;
	Lin_Equation(Lin_Equation&&)noexcept;
	Lin_Equation& operator=(Lin_Equation&& other) noexcept;

	int get_k() const noexcept;
	int get_b() const noexcept;

	 void print(std::ostream&) override;
	 void solve(std::ostream&) override;

};

