#include "Stack.h"

#include <iostream>

Stack::Stack() : Base() {
    std::cout << "[Stack] Конструктор без параметров, объект "
              << this << '\n';
}

Stack::Stack(int number) : Base(number) {
    std::cout << "[Stack] Конструктор с параметром, объект "
              << this << '\n';
}

Stack::Stack(const Stack& other) : Base(other) {
    std::cout << "[Stack] Конструктор копирования, объект "
              << this << '\n';
}

Stack& Stack::operator=(const Stack& other) {
    Base::operator=(other);
    return *this;
}

Stack::~Stack() {
    std::cout << "[Stack] Деструктор, объект "
              << this << '\n';
}

void Stack::push(int number) {
    int oldSize = size();

    enqueue(number);

    for (int i = 0; i < oldSize; ++i)
        rotate();
}

int Stack::pop() {
    return dequeue();
}

int Stack::getTop() const {
    return first();
}

void Stack::setTop(int number) {
    replaceAt(0, number);
}

int Stack::type() const {
    return 3;
}

Base* Stack::clone() const {
    return new Stack(*this);
}

void Stack::print(std::ostream& out) const {
    out << "Стек (слева вершина): ";
    printNumbers(out);
}