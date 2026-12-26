#pragma once
#include "Equation.h"

class Square_Equation :public Equation
{//ax^2+bx+c
private:
	int a;
	int b;
	int c;

public:
	Square_Equation(int a = 1, int b = 0,int c=0);
	Square_Equation(const Square_Equation& other);
	Square_Equation& operator=(const Square_Equation&);
	~Square_Equation() = default;
	Square_Equation(Square_Equation&&)noexcept;
	Square_Equation& operator=(Square_Equation&& other) noexcept;

	int get_a() const noexcept;
	int get_b() const noexcept;
	int get_c() const noexcept;

	void print(std::ostream&) override;
	void solve(std::ostream&) override;

};

