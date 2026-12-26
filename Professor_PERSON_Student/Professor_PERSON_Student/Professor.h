#pragma once
#include "Person.h"

class Professor : public Person {
    char* department;

public:
    Professor(const char* full_name = "", const char* department = "");
    Professor(const Professor& other);
    Professor& operator=(const Professor& other);
    ~Professor() noexcept override;
    Professor(Professor&& other) noexcept;
    Professor& operator=(Professor&& other) noexcept;
    

    void set_department(const char* new_department);
    const char* get_department() const noexcept;

    void print() const override;
};

