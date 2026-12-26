#include "Student.h"
int Student::next_id = 1;

Student::Student(const std::string& name, int course, int group, int record_book) :
	id(next_id++), name(name), course(course), group(group), record_book(record_book)
{
	if (name.empty()) {
		throw "Имя не может быть пустым";
	}
	if (course < 1 || course > 6) { 
		throw "Курс должен быть от 1 до 6"; 
	}

	if (group <= 0) {
		throw "Номер группы должен быть больше 0";
	}
	if (record_book <= 0) {
		throw "Номер зачётки должен быть больше 0";
	}
}

Student::Student(const Student& other) :
	id(next_id++), name(other.name), course(other.course), group(other.group), record_book(other.record_book) {
}

Student& Student::operator=(const Student& other)
{
	if (this != &other) {
		name = other.name;
		course = other.course;
		group = other.group;
	}
	return *this;
}

Student::~Student(){}

Student::Student(Student&& other) noexcept
	: id(next_id++), name(std::move(other.name)), course(other.course), group(other.group), record_book(other.record_book)
{
	other.name = "";
	other.course = 0;
	other.group = 0;
}

Student& Student::operator=(Student&& other) noexcept
{
	if (this != &other) {
		name = std::move(other.name);
		course = other.course;
		group = other.group;
		other.name = "";
		other.course = 0;
		other.group = 0;
	}
	return *this;
}

int Student::get_id()const noexcept { 
	return id; 
}
const std::string& Student::get_name()const noexcept { 
	return name; 
}
int Student::get_course()const noexcept { 
	return course; 
}
int Student::get_group()const noexcept {
	return group;
}
int Student::get_record_book()const noexcept {
	return record_book;
}

void Student::set_name(const std::string& new_name)
{
	if (new_name.empty()) {
		throw "Имя не может быть пустым";
	}
	name = new_name;
}
void Student::set_course(int new_course)
{
	if (new_course < 1 || new_course > 6) {
		throw "Курс должен быть от 1 до 6";
	}
	course = new_course;
}
void Student::set_group(int new_group)
{
	if (new_group <= 0) {
		throw "Номер группы должен быть больше 0";
	}
	group = new_group;
}

double Student::average()const { 
	return 0.0;
}

void Student::print(std::ostream& os) const
{
	os << "Студент №" << id << ": " << name << ", курс " << course
		<< ", группа " << group << ", зачётка " << record_book;
}

std::ostream& operator<<(std::ostream& out, const Student& stdnt)
{
	stdnt.print(out);
	return out;
}