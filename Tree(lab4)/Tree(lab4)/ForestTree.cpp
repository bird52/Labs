#include "ForestTree.h"
#include <iostream>
#include <utility>

ForestTree::ForestTree(const char* name, size_t age, Tree_type type,double wood_volume)
    : Tree(name, age, type), wood_volume(wood_volume) {
    if (wood_volume < 0) {
        throw "Количество древесины отрицательнo";
    }
}

ForestTree::ForestTree(const ForestTree& other)
    : Tree(other), wood_volume(other.wood_volume) {}

ForestTree& ForestTree::operator=(const ForestTree& other) {
    if (this != &other) {
        Tree::operator=(other);
        wood_volume = other.wood_volume;
    }
    return *this;
}

ForestTree::~ForestTree() noexcept {}

ForestTree::ForestTree(ForestTree&& other) noexcept
    : Tree(std::move(other)), wood_volume(other.wood_volume) {
    other.wood_volume = 0.0;
}

ForestTree& ForestTree::operator=(ForestTree&& other) noexcept {
    if (this != &other) {
        Tree::operator=(std::move(other));
        wood_volume = other.wood_volume;
        other.wood_volume = 0.0;
    }
    return *this;
}

void ForestTree::set_wood_volume(double new_volume) {
    if (new_volume < 0) {
        throw "Количество древесины  отрицательно";
    }
    wood_volume = new_volume;
}

double ForestTree::get_wood_volume() const noexcept {
    return wood_volume;
}

void ForestTree::print() const {
    std::cout << "Лесное дерево: " << get_name()
        << ", возраст " << get_age()
        << ", тип " << Tree::type_to_string(get_type())
        << ", древесина " << wood_volume << " м^3\n";
}

const char* ForestTree::kind() const {
    return "forest";
}