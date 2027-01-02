#include "FruitTree.h"
#include <iostream>
#include <utility>

FruitTree::FruitTree(const char* name, size_t age, Tree_type type,double harvest_mass, double average_storage)
    : Tree(name, age, type),harvest_mass(harvest_mass), average_storage(average_storage) {
    if (harvest_mass < 0) {
        throw "Масса урожая отрицательна";
    }
    if (average_storage < 0) {
        throw "Продолжительность хранения отрицательна";
    }
}

FruitTree::FruitTree(const FruitTree& other)
    : Tree(other), harvest_mass(other.harvest_mass),average_storage(other.average_storage) {}

FruitTree& FruitTree::operator=(const FruitTree& other) {
    if (this != &other) {
        Tree::operator=(other);
        harvest_mass = other.harvest_mass;
        average_storage = other.average_storage;
    }
    return *this;
}

FruitTree::~FruitTree() noexcept {}

FruitTree::FruitTree(FruitTree&& other) noexcept
    : Tree(std::move(other)),harvest_mass(other.harvest_mass),average_storage(other.average_storage) {
    other.harvest_mass = 0.0;
    other.average_storage = 0.0;
}

FruitTree& FruitTree::operator=(FruitTree&& other) noexcept {
    if (this != &other) {
        Tree::operator=(std::move(other));
        harvest_mass = other.harvest_mass;
        average_storage = other.average_storage;
        other.harvest_mass = 0.0;
        other.average_storage = 0.0;
    }
    return *this;
}

void FruitTree::set_harvest_mass(double new_mass) {
    if (new_mass < 0) {
        throw "Масса урожая не может быть отрицательной";
    }
    harvest_mass = new_mass;
}

void FruitTree::set_average_storage(double new_storage) {
    if (new_storage < 0) {
        throw "Продолжительность хранения не может быть отрицательной";
    }
    average_storage = new_storage;
}

double FruitTree::get_harvest_mass() const noexcept {
    return harvest_mass;
}

double FruitTree::get_average_storage() const noexcept {
    return average_storage;
}

void FruitTree::print() const {
    std::cout << "Плодовое дерево: " << get_name()
        << ", возраст " << get_age()
        << ", тип " << Tree::type_to_string(get_type())
        << ", урожай " << harvest_mass << " кг"
        << ", хранение " << average_storage << " дн.\n";
}

const char* FruitTree::kind() const {
    return "fruit";
}