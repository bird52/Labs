#pragma once
#include <iostream>
#include <string>
#include <utility>
#include <stdexcept>
class Student
{
protected:
	const int id;
	static int next_id;
	std::string name;
	int course;
	int group;
	const int record_book;
public:
	Student() = delete;
	Student(const std::string& name, int course, int group, int record_book);
	Student(const Student& other);
	Student& operator=(const Student& other);
	virtual ~Student();
	Student(Student&& other)noexcept;
	Student& operator=(Student&& other)noexcept;

	int get_id()const noexcept;
	const std::string& get_name()const noexcept;
	int get_course()const noexcept;
	int get_group()const noexcept;
	int get_record_book()const noexcept;

	void set_name(const std::string& new_name);
	void set_course(int new_course);
	void set_group(int new_group);

	virtual double average()const;
	virtual void print(std::ostream& os) const;

	friend std::ostream& operator<<(std::ostream& out, const Student& stdnt);
};