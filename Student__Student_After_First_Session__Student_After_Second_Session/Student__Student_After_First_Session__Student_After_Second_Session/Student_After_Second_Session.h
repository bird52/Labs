#pragma once
#include "Student_After_First_Session.h"

class Student_After_Second_Session : public Student_After_First_Session
{
private:
	int second_session_grades[5];
public:
	Student_After_Second_Session() = delete;
	Student_After_Second_Session(const std::string& name, int course, int group,int record_book, const int g1[4], const int g2[5]);
	Student_After_Second_Session(const Student_After_Second_Session& other);
	Student_After_Second_Session& operator=(const Student_After_Second_Session& other);
	~Student_After_Second_Session() override;
	Student_After_Second_Session(Student_After_Second_Session&& other) noexcept;
	Student_After_Second_Session& operator=(Student_After_Second_Session&& other) noexcept;

	int get_second_grade(int index) const;
	void set_second_grade(int index, int value);

	double average() const override;
	void print(std::ostream& os) const override;

	friend std::ostream& operator<<(std::ostream& out, const Student_After_Second_Session& stdnt);
};