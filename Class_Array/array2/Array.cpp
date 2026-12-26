#include "Array.h"
#include <cmath>
#include<iostream>
#include <algorithm>

// статические переменные
int Array::counter = 0;
int Array::next_id = 0;

Array::Array(int new_size) : id(++next_id)
{
	if (new_size <= 0) {
		throw "Размер должен быть положительным";
	}
	size = new_size;
	capacity = static_cast<int>(std::pow(2, (std::log2(size) + 1)));
	arr = new int[capacity] {};
	++counter;
}

Array::Array(const Array& other) :size(other.size),
capacity(other.capacity), arr(new int[other.capacity] {}), id(++next_id) {
	if (capacity < size) {
		throw "capacity меньше size";
	}
	for (int i = 0; i < size; ++i) {
		arr[i] = other.arr[i];
	}
	++counter;
}
Array::Array(Array&& other)noexcept :size(other.size),
capacity(other.capacity), arr(other.arr), id(++next_id)
{
	other.size = 0;
	other.capacity = 0;
	other.arr = nullptr;
	++counter;
}

Array::~Array() {
	if (arr != nullptr) {//защита от двойного удал
		delete[] arr;
		arr = nullptr;
	}
	--counter;
}
int Array::get_size() const noexcept
{
	return size;
}
int Array::get_capacity() const noexcept
{
	return capacity;
}
int Array::get_id() const noexcept
{
	return id;
}
int Array::get_counter() noexcept
{
	return counter;
}
bool Array::is_sorted() const noexcept
{
	for (int i = 1; i < size; ++i) {
		if (arr[i - 1] > arr[i]) {
			return false;
		}
	}
	return true;
}
bool Array::is_empty() const noexcept
{
	return size == 0;
}
bool Array::operator==(const Array& other)const {
	if (size != other.size) {
		return false;
	}
	for (int i = 0; i < size; ++i) {
		if (arr[i] != other.arr[i]) {
			return false;
		}
	}
	return true;
}
bool Array::operator!=(const Array& other)const {
	return!(*this == other);
}
int Array::find(int value) const
{
	for (int i = 0; i < size; ++i) {
		if (arr[i] == value) {
			return i;
		}
	}
	return -1;
}
int Array::count(int elem) const
{
	int  temp = 0;
	for (int i = 0; i < size; ++i) {
		if (arr[i] == elem) {
			++temp;
		}
	}
	return temp;
}
int Array::min() const
{
	if (size == 0) {
		throw "размер 0";
	}
	int minimum = arr[0];
	for (int i = 1; i < size; ++i) {
		if (arr[i] < minimum) {
			minimum = arr[i];
		}
	}
	return minimum;
}
int Array::max() const
{
	if (size == 0) {
		throw "размер";
	}
	int maxcimum = arr[0];
	for (int i = 1; i < size; ++i) {
		if (arr[i] > maxcimum) {
			maxcimum = arr[i];
		}
	}
	return maxcimum;
}
long long Array::sum() const noexcept
{
	long long result = 0;
	for (int i = 0; i < size; ++i) {
		result += arr[i];
	}
	return result;

}
double Array::average() const
{
	if (size == 0) {
		throw "Массив пуст";
	}
	return static_cast<double>(sum()) / size;
}
int& Array::operator[](int index) {
	return arr[index];
}

const int& Array::operator[](int index) const {
	return arr[index];
}
void Array::push_front(int elem) {
	if (size == capacity) {
		int new_capacity =static_cast<int>(std::pow(2, (std::log2(size) + 1)));
		reallocate(new_capacity);
	}
	for (int i = size; i > 0; --i) {
		arr[i] = arr[i - 1];
	}
	arr[0] = elem;
	++size;
}
void Array::push_back(int elem)
{
	if (size == capacity) {
		grow();
	}
	arr[size++] = elem;
}
void Array::pop_front() {
	if (size == 0) {
		throw "МАССИВ ПУСТ";
		for (int i = 1; i < size; ++i) {
			arr[i - 1] = arr[i];
		}
		--size;
	}
}
void Array::pop_back()
{
	if (size > 0) {
		--size;
	}
}
void Array::reverse() noexcept
{
	for (int i = 0, j = size - 1; i < j; ++i, --j) {
		std::swap(arr[i], arr[j]);
	}
}
void Array::swap(Array& other) noexcept
{
	std::swap(arr, other.arr);
	std::swap(size, other.size);
	std::swap(capacity, other.capacity);
}
void Array::fill(int value) noexcept
{
	for (int i = 0; i < size; ++i) {
		arr[i] = value;
	}
}
void Array::clear() noexcept
{
	size = 0;
}

Array* Array::clone() const
{
	return new Array(*this);
}


void Array::erase(int index)
{
	if (index < 0 || index >= size) {
		throw " индекса нет";
	}
	for (int i = index; i < size - 1; ++i) {
		arr[i] = arr[i + 1];
	}
	--size;
}

void Array::reserve(int n)
{
	if (n < 0) {
		throw " отрицателное число";
	}
	if (n > capacity) {
		reallocate(n);
	}
}


void Array::resize(int new_size)
{
	if (new_size < 0) {
		throw " отрицательный размер";
	}
	if (new_size > capacity) {
		reallocate(new_size);
	}
	for (int i = size; i < new_size; ++i) {
		arr[i] = 0;
	}
	size = new_size;
}

Array& Array::operator=(const Array& other) {
	if (this != &other) {
		int* temp = new int[other.capacity] {};
		if (other.capacity < other.size) {
			delete[] temp;
			throw "capacity меньше size";
		}
		for (int i = 0; i < other.size; ++i) {
			temp[i] = other.arr[i];
		}
		delete[] arr;
		arr = temp;
		size = other.size;
		capacity = other.capacity;
	}
	return *this;
}


Array& Array::operator=(Array&& other)noexcept {
	if (this != &other) {
		delete[] arr;
		size = other.size;
		capacity = other.capacity;
		arr = other.arr;

		other.arr = nullptr;
		other.size = 0;
		other.capacity = 0;

	}
	return *this;
}

void Array::print()const {
	for (int i = 0; i < size; ++i) {
		std::cout << arr[i] << " ";
	}
	std::cout << '\n' << " size " << size << '\n' << " capacity " << capacity << '\n';
}

void Array::reallocate(int new_capacity)
{
	int* new_arr = new int[new_capacity] {};
	if (new_capacity < size) {
		delete[] new_arr;
		throw "new_capacity меньше size";
	}
	for (int i = 0; i < size; ++i) {
		new_arr[i] = arr[i];
	}
	delete[] arr;
	arr = new_arr;
	capacity = new_capacity;
}

void Array::grow()
{
	int new_capacity = static_cast<int>(std::pow(2, (std::log2(size) + 1)));;
	int* temp = new int[new_capacity] {};
	if (new_capacity < size) {
		delete[] temp;
		throw "new_capacity меньше size";
	}

	for (int i = 0; i < size; ++i) {
		temp[i] = arr[i];
	}
	delete[] arr;
	arr = temp;
	capacity = new_capacity;
}

std::ostream& operator<<(std::ostream& out, const Array& ar)
{
	out << "[ ";
	for (int i = 0; i < ar.get_size(); ++i) {
		out << ar[i] << " ";
	}
	out << "]";
	return out;
}

