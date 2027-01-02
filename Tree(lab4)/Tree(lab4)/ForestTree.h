#pragma once
#include "Tree.h"

class ForestTree : public Tree {
    double wood_volume;
public:
    ForestTree(const char* name = "", size_t age = 0,Tree_type type = Tree_type::DECIDUOUS,double wood_volume = 0.0);
    ForestTree(const ForestTree& other);
    ForestTree& operator=(const ForestTree& other);
    ~ForestTree() noexcept override;
    ForestTree(ForestTree&& other) noexcept;
    ForestTree& operator=(ForestTree&& other) noexcept;

    void set_wood_volume(double new_volume);
    double get_wood_volume() const noexcept;

    void print() const override;
    const char* kind() const override;
};