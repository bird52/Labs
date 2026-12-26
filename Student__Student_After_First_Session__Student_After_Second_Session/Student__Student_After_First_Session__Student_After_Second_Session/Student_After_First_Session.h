#pragma once
#include "Student.h"

class Student_After_First_Session : public Student
{
protected:
	int grades[4];
public:
	Student_After_First_Session() = delete;
	Student_After_First_Session(const std::string& name, int course, int group,int record_book, const int g[4]);
	Student_After_First_Session(const Student_After_First_Session& other);
	Student_After_First_Session& operator=(const Student_After_First_Session& other);
	~Student_After_First_Session() override;
	Student_After_First_Session(Student_After_First_Session&& other) noexcept;
	Student_After_First_Session& operator=(Student_After_First_Session&& other) noexcept;

	int get_grade(int index) const;
	void set_grade(int index, int value);

	double average() const override;
	void print(std::ostream& os) const override;

	friend std::ostream& operator<<(std::ostream& out, const Student_After_First_Session& stdnt);
};