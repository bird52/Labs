
#pragma once
#include <ostream> 

class Array
	//придумать поле айди 
{
public:
	Array(int = 8);
	Array(const Array&);
	Array(Array&&)noexcept;
	~Array();

	int get_size()const noexcept;
	int get_capacity()const noexcept;
	int get_id() const noexcept;
	static int get_counter() noexcept;

	bool is_sorted() const noexcept;
	bool is_empty()const noexcept;
	bool operator==(const Array&) const;
	bool operator!=(const Array&) const;

	int find(int) const;
	int count(int) const;
	int min() const;
	int max() const;
	long long sum() const noexcept;
	double average() const;

	int& operator[](int);
	const int& operator[](int) const;

	void push_front(int);
	void push_back(int);
	void pop_front();
	void pop_back();
	void reverse() noexcept;
	void swap(Array&) noexcept;
	void fill(int) noexcept;
	void clear()   noexcept;
	Array* clone() const;

	void erase(int);
	void reserve(int);
	void resize(int);

	Array& operator=(const Array&);
	Array& operator=(Array&&)noexcept;

	void print() const;
	friend std::ostream& operator<<(std::ostream&, const Array&);
private:
	int size;
	int capacity;
	int* arr;
	int id;
	static int counter;
	static int next_id;
	void reallocate(int);
	void grow();
};
