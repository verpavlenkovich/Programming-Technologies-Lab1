#include "Deque.h"

#include <iostream>
#include <stdexcept>

Deque::Deque() : Base() {
    std::cout << "[Deque] Конструктор без параметров, объект "
              << this << '\n';
}

Deque::Deque(int number) : Base(number) {
    std::cout << "[Deque] Конструктор с параметром, объект "
              << this << '\n';
}

Deque::Deque(const Deque& other) : Base(other) {
    std::cout << "[Deque] Конструктор копирования, объект "
              << this << '\n';
}

Deque& Deque::operator=(const Deque& other) {
    Base::operator=(other);
    return *this;
}

Deque::~Deque() {
    std::cout << "[Deque] Деструктор, объект "
              << this << '\n';
}

void Deque::pushFront(int number) {
    int oldSize = size();

    enqueue(number);

    for (int i = 0; i < oldSize; ++i)
        rotate();
}

void Deque::pushBack(int number) {
    enqueue(number);
}

int Deque::popFront() {
    return dequeue();
}

int Deque::popBack() {
    if (empty())
        throw std::underflow_error(
            "Дек пуст: удалить элемент с конца нельзя."
        );

    int shifts = size() - 1;

    for (int i = 0; i < shifts; ++i)
        rotate();

    return dequeue();
}

int Deque::getFront() const {
    return first();
}

int Deque::getBack() const {
    return valueAt(size() - 1);
}

void Deque::setFront(int number) {
    replaceAt(0, number);
}

void Deque::setBack(int number) {
    replaceAt(size() - 1, number);
}

int Deque::type() const {
    return 2;
}

Base* Deque::clone() const {
    return new Deque(*this);
}

void Deque::print(std::ostream& out) const {
    out << "Дек (слева начало): ";
    printNumbers(out);
}