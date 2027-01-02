#pragma once
#include <iosfwd>

enum class Tree_type {
    DECIDUOUS,
    CONIFEROUS
};

class Tree {
protected:
    char* name;
    size_t age;
    Tree_type type;
    static char* deep_copy(const char* str);
    static const char* type_to_string(Tree_type _type) noexcept;
public:
    Tree(const char* name = "", size_t age = 0, Tree_type type = Tree_type::DECIDUOUS);
    Tree(const Tree& other);
    Tree& operator=(const Tree& other);
    virtual ~Tree();
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;

    void set_name(const char* new_name);
    void set_age(size_t new_age);
    void set_type(Tree_type new_type);

    const char* get_name() const noexcept;
    size_t get_age() const noexcept;
    Tree_type get_type() const noexcept;

    virtual void print() const = 0;
    virtual const char* kind() const = 0;
};