#pragma once
#include "Tree.h"

class FruitTree : public Tree {
    double harvest_mass;
    double average_storage;

public:
    FruitTree(const char* name = "", size_t age = 0,Tree_type type = Tree_type::DECIDUOUS,
        double harvest_mass = 0.0, double average_storage = 0.0);
    FruitTree(const FruitTree& other);
    FruitTree& operator=(const FruitTree& other);
    ~FruitTree() noexcept override;
    FruitTree(FruitTree&& other) noexcept;
    FruitTree& operator=(FruitTree&& other) noexcept;

    void set_harvest_mass(double new_mass);
    void set_average_storage(double new_storage);
    double get_harvest_mass() const noexcept;
    double get_average_storage() const noexcept;

    void print() const override;
    const char* kind() const override;
};