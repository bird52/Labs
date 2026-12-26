#include "Student_After_Second_Session.h"

Student_After_Second_Session::Student_After_Second_Session(const std::string& name, int course,int group, int record_book, const int g1[4], const int g2[5]) :
	Student_After_First_Session(name, course, group, record_book, g1){
	for (int i = 0; i < 5; ++i) {
		if (g2[i] < 1 || g2[i] > 5) {
			throw "Оценка должна быть от 1 до 5";
		}
		second_session_grades[i] = g2[i];
	}
}

Student_After_Second_Session::Student_After_Second_Session(const Student_After_Second_Session& other) :
	Student_After_First_Session(other){
	for (int i = 0; i < 5; ++i) {
		second_session_grades[i] = other.second_session_grades[i];
	}
}

Student_After_Second_Session& Student_After_Second_Session::operator=(const Student_After_Second_Session& other){
	if (this != &other) {
		Student_After_First_Session::operator=(other);
		for (int i = 0; i < 5; ++i) {
			second_session_grades[i] = other.second_session_grades[i];
		}
	}
	return *this;
}

Student_After_Second_Session::~Student_After_Second_Session() {}

Student_After_Second_Session::Student_After_Second_Session(Student_After_Second_Session&& other) noexcept :
	Student_After_First_Session(std::move(other)){
	for (int i = 0; i < 5; ++i) {
		second_session_grades[i] = other.second_session_grades[i];
		other.second_session_grades[i] = 0;
	}
}

Student_After_Second_Session& Student_After_Second_Session::operator=(Student_After_Second_Session&& other) noexcept{
	if (this != &other) {
		Student_After_First_Session::operator=(std::move(other));
		for (int i = 0; i < 5; ++i) {
			second_session_grades[i] = other.second_session_grades[i];
			other.second_session_grades[i] = 0;
		}
	}
	return *this;
}

int Student_After_Second_Session::get_second_grade(int index) const{
	if (index < 0 || index >= 5) {
		throw "Неверный индекс оценки";
	}
	return second_session_grades[index];
}

void Student_After_Second_Session::set_second_grade(int index, int value){
	if (index < 0 || index >= 5) {
		throw "Неверный индекс оценки";
	}
	if (value < 1 || value > 5) {
		throw "Оценка должна быть от 1 до 5";
	}
	second_session_grades[index] = value;
}

double Student_After_Second_Session::average() const
{
	double sum = 0;
	for (int i = 0; i < 4; ++i) {
		sum += grades[i];
	}
	for (int i = 0; i < 5; ++i) {
		sum += second_session_grades[i];
	}
	return sum / 9.0;
}

void Student_After_Second_Session::print(std::ostream& os) const{
	Student_After_First_Session::print(os);
	os << ", оценки 2-й сессии: [";
	for (int i = 0; i < 5; ++i) {
		if (i) os << ", ";
		os << second_session_grades[i];
	}
	os << "]";
}

std::ostream& operator<<(std::ostream& out, const Student_After_Second_Session& stdnt){
	stdnt.print(out);
	return out;
}