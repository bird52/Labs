#include "Equation.h"

int Equation::next_id = 1;

Equation::Equation() : id(next_id++) {}

Equation::Equation(const Equation& other) : id(next_id++) {}

int Equation::get_id() const noexcept   
{
    return id;
}