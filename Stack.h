#ifndef NUMBER_STACK_H
#define NUMBER_STACK_H

#include "Base.h"

class Stack : public Base {
public:
    Stack();
    explicit Stack(int number);
    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
    ~Stack() override;

    void push(int number);
    int pop();

    int getTop() const;
    void setTop(int number);

    int type() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
};

#endif