#include "Professor.h"
#include <utility>
#include <iostream>

Professor::Professor(const char* const full_name, const char* const department): Person(full_name), department(deep_copy(department)) {}

Professor::Professor(const Professor& other): Person(other), department(deep_copy(other.department)) {}

Professor& Professor::operator=(const Professor& other) {
    if (this != &other) {
        char* const new_department = deep_copy(other.department);
        Person::operator=(other);
        delete[] department;
        department = new_department;
    }
    return *this;
}

Professor::~Professor() noexcept {
    delete[] department;
}

Professor::Professor(Professor&& other) noexcept: Person(std::move(other)), department(other.department) {
    other.department = nullptr;
}

Professor& Professor::operator=(Professor&& other) noexcept {
    if (this != &other) {
        Person::operator=(std::move(other));
        delete[] department;
        department = other.department;
        other.department = nullptr;
    }
    return *this;
}

void Professor::set_department(const char* const new_department) {
    char* const temp = deep_copy(new_department);
    delete[] department;
    department = temp;
}

const char* Professor::get_department() const noexcept
{
    if (department == nullptr) {
        return "";
    }
    return department;
}
void Professor::print() const {
    std:: cout << "Преподаватель: " << get_full_name() << ", кафедра " << get_department() << '\n';
}

