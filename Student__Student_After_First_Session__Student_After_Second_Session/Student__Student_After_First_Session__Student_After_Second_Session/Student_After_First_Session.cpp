#include "Student_After_First_Session.h"

Student_After_First_Session::Student_After_First_Session(const std::string& name, int course, int group, int record_book, const int g[4]) :
	Student(name, course, group, record_book){
	for (int i = 0; i < 4; ++i) {
		if (g[i] < 2 || g[i] > 5) {
			throw "Оценка должна быть от 2 до 5";
		}
		grades[i] = g[i];
	}
}

Student_After_First_Session::Student_After_First_Session(const Student_After_First_Session& other) :Student(other){
	for (int i = 0; i < 4; ++i) {
		grades[i] = other.grades[i];
	}
}

Student_After_First_Session& Student_After_First_Session::operator=(const Student_After_First_Session& other){
	if (this != &other) {
		Student::operator=(other);
		for (int i = 0; i < 4; ++i) {
			grades[i] = other.grades[i];
		}
	}
	return *this;
}

Student_After_First_Session::~Student_After_First_Session() {}

Student_After_First_Session::Student_After_First_Session(Student_After_First_Session&& other) noexcept :Student(std::move(other)){
	for (int i = 0; i < 4; ++i) {
		grades[i] = other.grades[i];
		other.grades[i] = 0;
	}
}

Student_After_First_Session& Student_After_First_Session::operator=(Student_After_First_Session&& other) noexcept{
	if (this != &other) {
		Student::operator=(std::move(other));
		for (int i = 0; i < 4; ++i) {
			grades[i] = other.grades[i];
			other.grades[i] = 0;
		}
	}
	return *this;
}

int Student_After_First_Session::get_grade(int index) const
{
	if (index < 0 || index >= 4) {
		throw "Неверный индекс оценки";
	}
	return grades[index];
}

void Student_After_First_Session::set_grade(int index, int value)
{
	if (index < 0 || index >= 4) {
		throw "Неверный индекс оценки";
	}
	if (value < 2 || value > 5) {
		throw "Оценка должна быть от 2 до 5";
	}
	grades[index] = value;
}

double Student_After_First_Session::average() const
{
	double sum = 0;
	for (int i = 0; i < 4; ++i) {
		sum += grades[i];
	}
	return sum / 4.0;
}

void Student_After_First_Session::print(std::ostream& os) const
{
	Student::print(os);
	os << ", оценки: [";
	for (int i = 0; i < 4; ++i) {
		if (i) os << ", ";
		os << grades[i];
	}
	os << "]";
}

std::ostream& operator<<(std::ostream& out, const Student_After_First_Session& stdnt)
{
	stdnt.print(out);
	return out;
}