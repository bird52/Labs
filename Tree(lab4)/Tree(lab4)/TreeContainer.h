#pragma once
#include "Tree.h"
#include <vector>
#include <string>
#include <cstddef>

class TreeContainer {
    std::vector<Tree*> trees;

    TreeContainer(const TreeContainer&) = delete;
    TreeContainer& operator=(const TreeContainer&) = delete;

public:
    TreeContainer();
    ~TreeContainer();

    void add(Tree* tree);
    void load_from_file(const std::string& filename);

    void print_all() const;
    void print_sorted() const;

    int count_by_type(Tree_type type) const;
    int count_by_kind(const char* kind) const;

    size_t size() const noexcept;
    void clear() noexcept;
};