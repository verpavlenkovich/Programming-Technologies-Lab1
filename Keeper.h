
#ifndef KEEPER_H
#define KEEPER_H

#include "Base.h"
#include <string>

class Keeper {
private:
    Base** objects_;
    int count_;
    int capacity_;

    void reserve(int capacity);
    void swap(Keeper& other);

public:
    Keeper();
    explicit Keeper(int capacity);
    Keeper(const Keeper& other);
    Keeper& operator=(const Keeper& other);
    ~Keeper();

    int size() const;

    Base& at(int index);
    const Base& at(int index) const;

    Base& get(int index);
    const Base& get(int index) const;
    void set(int index, const Base& object);

    void add(const Base& object);
    void remove(int index);
    void duplicate(int index);

    void print(std::ostream& out) const;

    void save(const std::string& filename) const;
    void load(const std::string& filename);
};

#endif