#pragma once
#include "Person.h"
#include <iostream>
class Student :public Person
{private:
	int course;
	int group;
public:
	Student(const char* full_name = "", int course = 0, int group = 0);
	Student(const Student& other);
	Student& operator=(const Student& other);
	~Student() noexcept override;
	Student(Student&& other)noexcept;
	Student& operator=( Student&& other)noexcept;

	void set_course(int year);
	void set_group(int grouping );
	int get_course() const noexcept;
	int get_group() const noexcept;

	void print()const override;
};
