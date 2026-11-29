#include "List.h"

#include <iostream>
#include <stdexcept>

List::List() : Base() {
    std::cout << "[List] Конструктор без параметров, объект "
              << this << '\n';
}

List::List(int number) : Base(number) {
    std::cout << "[List] Конструктор с параметром, объект "
              << this << '\n';
}

List::List(const List& other) : Base(other) {
    std::cout << "[List] Конструктор копирования, объект "
              << this << '\n';
}

List& List::operator=(const List& other) {
    Base::operator=(other);
    return *this;
}

List::~List() {
    std::cout << "[List] Деструктор, объект "
              << this << '\n';
}

void List::append(int number) {
    enqueue(number);
}

void List::insert(int index, int number) {
    if (index < 0 || index > size())
        throw std::out_of_range(
            "Неверная позиция для вставки в список."
        );

    int oldSize = size();

    for (int i = 0; i < index; ++i)
        rotate();

    enqueue(number);

    for (int i = 0; i < oldSize - index; ++i)
        rotate();
}

int List::erase(int index) {
    if (index < 0 || index >= size())
        throw std::out_of_range(
            "Неверная позиция для удаления из списка."
        );

    int oldSize = size();

    for (int i = 0; i < index; ++i)
        rotate();

    int removed = dequeue();

    for (int i = 0; i < oldSize - index - 1; ++i)
        rotate();

    return removed;
}

int List::get(int index) const {
    return valueAt(index);
}

void List::set(int index, int number) {
    replaceAt(index, number);
}

int List::operator[](int index) const {
    return get(index);
}

int List::type() const {
    return 1;
}

Base* List::clone() const {
    return new List(*this);
}

void List::print(std::ostream& out) const {
    out << "Список: ";
    printNumbers(out);
}