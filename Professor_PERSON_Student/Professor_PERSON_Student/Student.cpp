#include "Student.h"
#include <utility>

Student::Student(const char* full_name, int course, int group) :Person(full_name) {
	if (course < 0 || group < 0) {
		throw "misteka";
	}
		this->course = course;
		this->group = group;
}

Student::Student(const Student& other):Person(other),course(other.course),group(other.group){}

Student& Student::operator=(const Student& other)
{
	if (this != &other) {
		Person::operator=(other);
		course = other.course;
		group = other.group;
	}
	return *this;
}

Student::~Student() noexcept{}

Student::Student(Student&& other) noexcept :Person(std::move(other)), course(other.course), group(other.group) {
	other.course = 0;
	other.group = 0;
}

Student& Student::operator=(Student&& other) noexcept
{
	if (this != &other) {
		Person::operator=(std::move(other));
		course = other.course;
		group = other.group;
		other.course = 0;
		other.group = 0;
	}
	return *this;
}

void Student::set_course(int year)
{
	if (year < 0) throw "course < 0" ;
	course = year;
}

void Student::set_group(int grouping)
{
	if (grouping < 0) throw "group < 0";
	group = grouping;
}

int Student::get_course() const noexcept
{
	return course;
}

int Student::get_group() const noexcept
{
	return group;
}

void Student::print() const {
	std::cout << "Студент: " << get_full_name() << ", курс " << get_course() << ", группа " << get_group() << '\n';
}

