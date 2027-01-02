#include "TreeContainer.h"
#include "ForestTree.h"
#include "FruitTree.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cstring>

TreeContainer::TreeContainer() {}

TreeContainer::~TreeContainer() {
    clear();
}

void TreeContainer::add(Tree* tree) {
    if (!tree) {
        throw "nullptr";
    }
    trees.push_back(tree);
}

void TreeContainer::load_from_file(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw "Не удалось открыть файл";
    }

    std::string kind;
    while (in >> kind) {
        if (kind == "forest") {
            std::string name;
            size_t age;
            int type_int;
            double volume;

            in >> std::ws;
            std::getline(in, name);
            in >> age >> type_int >> volume;

            Tree_type t = Tree_type::DECIDUOUS;
            if (type_int == 1) {
                t = Tree_type::CONIFEROUS;
            }

            add(new ForestTree(name.c_str(), age, t, volume));
        }
        else if (kind == "fruit") {
            std::string name;
            size_t age;
            int type_int;
            double mass;
            double storage;

            in >> std::ws;
            std::getline(in, name);
            in >> age >> type_int >> mass >> storage;

            Tree_type t = Tree_type::DECIDUOUS;
            if (type_int == 1) {
                t = Tree_type::CONIFEROUS;
            }

            add(new FruitTree(name.c_str(), age, t, mass, storage));
        }
        else {
            std::string dummy;
            std::getline(in, dummy);
        }
    }
}

void TreeContainer::print_all() const {
    if (trees.empty()) {
        std::cout << "Контейнер пуст\n";
        return;
    }
    for (size_t i = 0; i < trees.size(); ++i) {
        trees[i]->print();
    }
}

void TreeContainer::print_sorted() const {
    if (trees.empty()) {
        std::cout << "Контейнер пуст\n";
        return;
    }

    std::vector<Tree*> sorted = trees;
    std::sort(sorted.begin(), sorted.end(),
        [](const Tree* a, const Tree* b) {
            int cmp = std::strcmp(a->get_name(), b->get_name());
            if (cmp != 0) {
                return cmp < 0;
            }
            return a->get_age() > b->get_age();
        });

    for (size_t i = 0; i < sorted.size(); ++i) {
        sorted[i]->print();
    }
}

int TreeContainer::count_by_type(Tree_type type) const {
    int n = 0;
    for (size_t i = 0; i < trees.size(); ++i) {
        if (trees[i]->get_type() == type) {
            ++n;
        }
    }
    return n;
}

int TreeContainer::count_by_kind(const char* kind) const {
    int n = 0;
    for (size_t i = 0; i < trees.size(); ++i) {
        if (std::strcmp(trees[i]->kind(), kind) == 0) {
            ++n;
        }
    }
    return n;
}

size_t TreeContainer::size() const noexcept {
    return trees.size();
}

void TreeContainer::clear() noexcept {
    for (size_t i = 0; i < trees.size(); ++i) {
        delete trees[i];
    }
    trees.clear();
}