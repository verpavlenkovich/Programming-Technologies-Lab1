#ifndef NUMBER_LIST_H
#define NUMBER_LIST_H

#include "Base.h"

class List : public Base {
public:
    List();
    explicit List(int number);
    List(const List& other);
    List& operator=(const List& other);
    ~List() override;

    void append(int number);
    void insert(int index, int number);
    int erase(int index);

    int get(int index) const;
    void set(int index, int number);

    int operator[](int index) const;

    int type() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
};

#endif
