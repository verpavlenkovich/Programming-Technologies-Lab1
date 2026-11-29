#ifndef NUMBER_DEQUE_H
#define NUMBER_DEQUE_H

#include "Base.h"

class Deque : public Base {
public:
    Deque();
    explicit Deque(int number);
    Deque(const Deque& other);
    Deque& operator=(const Deque& other);
    ~Deque() override;

    void pushFront(int number);
    void pushBack(int number);

    int popFront();
    int popBack();

    int getFront() const;
    int getBack() const;

    void setFront(int number);
    void setBack(int number);

    int type() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
};

#endif