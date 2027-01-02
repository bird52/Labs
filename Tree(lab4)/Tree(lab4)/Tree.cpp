#define _CRT_SECURE_NO_WARNINGS
#include "Tree.h"
#include <cstring>
#include <iostream>

char* Tree::deep_copy(const char* str) {
    if (!str) {
        str = "";
    }
    char* temp = new char[strlen(str) + 1];
    strcpy(temp, str);
    return temp;
}

const char* Tree::type_to_string(Tree_type t) noexcept {
    if (t == Tree_type::DECIDUOUS) {
        return "лиственное";
    }
    if (t == Tree_type::CONIFEROUS) {
        return "хвойное";
    }
    return "неизвестно";
}

Tree::Tree(const char* name, size_t age, Tree_type type)
    : name(deep_copy(name)), age(age), type(type) {
}

Tree::Tree(const Tree& other)
    : name(deep_copy(other.name)), age(other.age), type(other.type) {
}

Tree& Tree::operator=(const Tree& other) {
    if (this != &other) {
        char* const new_name = deep_copy(other.name);
        delete[] name;
        name = new_name;
        age = other.age;
        type = other.type;
    }
    return *this;
}

Tree::~Tree() {
    delete[] name;
}

Tree::Tree(Tree&& other) noexcept
    : name(other.name), age(other.age), type(other.type) {
    other.name = nullptr;
    other.age = 0;
}

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        delete[] name;
        name = other.name;
        age = other.age;
        type = other.type;
        other.name = nullptr;
        other.age = 0;
    }
    return *this;
}

void Tree::set_name(const char* new_name) {
    char* temp = deep_copy(new_name);
    delete[] name;
    name = temp;
}

void Tree::set_age(size_t new_age) {
    age = new_age;
}

void Tree::set_type(Tree_type new_type) {
    type = new_type;
}

const char* Tree::get_name() const noexcept {
    if (name != nullptr) {
        return name;
    }
    return "";
}

size_t Tree::get_age() const noexcept {
    return age;
}

Tree_type Tree::get_type() const noexcept {
    return type;
}