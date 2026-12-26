#define _CRT_SECURE_NO_WARNINGS
#include "Person.h"
#include <cstring>
#include<iostream>

char* Person::deep_copy(const char* str)
{
	if (!str) {
		str = "";
	}
	char* temp = new char[strlen(str) + 1];
	strcpy(temp, str);
	return temp;
}

Person::Person(const char* full_name) :full_name(deep_copy(full_name)){}

Person::Person(const Person& other):full_name(deep_copy(other.full_name)) {}
Person& Person::operator=(const Person& other)
{
	if (this != &other) {
		char* const new_full_name = deep_copy(other.full_name);
		delete[] full_name;
		full_name = new_full_name;
	}
	return *this;
}

Person::~Person() {
	delete[] full_name;
}

Person::Person(Person&& other) noexcept:full_name(other.full_name){
	other.full_name = nullptr;
}

Person& Person::operator=(Person&& other) noexcept
{ 
	if (this != &other) {
		delete[] full_name;
		full_name = other.full_name;
		other.full_name = nullptr;
	}
	return *this;
	
}

void Person::set_full_name(const char* new_full_name)
{
		char* temp = deep_copy(new_full_name);
		delete[] full_name;
		full_name = temp;
}

const char* Person::get_full_name() const noexcept
{
	if (full_name != nullptr) {
		return full_name;
	}
	else {
		return "";
	}
}

void Person::print() const
{
	if (full_name != nullptr) {
		std::cout << full_name;    
	}
	else {
		std::cout << "nullptr";      
	}
}
	

