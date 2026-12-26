#pragma once
#include <iosfwd>
class Person
{protected:
	char* full_name;
	static char* deep_copy(const char* str);
public:
	Person(const char* full_name = "");
	Person(const Person& other);
	Person& operator=(const Person& other);
	virtual ~Person();
	Person(Person&& other) noexcept;
	Person& operator=( Person&& other)noexcept;

	void set_full_name(const char* new_full_name);
	const char* get_full_name()const noexcept;

	virtual void print()const;


};

