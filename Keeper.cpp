
#include "Keeper.h"
#include "List.h"
#include "Deque.h"
#include "Stack.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <climits>

Keeper::Keeper()
    : objects_(nullptr), count_(0), capacity_(0) {

    std::cout << "[Keeper] Конструктор без параметров, объект "
              << this << '\n';
}

Keeper::Keeper(int capacity) : Keeper() {
    if (capacity < 0)
        throw std::invalid_argument(
            "Вместимость Keeper не может быть отрицательной."
        );

    reserve(capacity);

    std::cout << "[Keeper] Конструктор с параметром, объект "
              << this << '\n';
}

Keeper::Keeper(const Keeper& other) : Keeper() {
    try {
        reserve(other.capacity_);

        for (int i = 0; i < other.count_; ++i) {
            objects_[count_] = other.objects_[i]->clone();
            ++count_;
        }
    }
    catch (...) {
        for (int i = 0; i < count_; ++i)
            delete objects_[i];

        delete[] objects_;
        throw;
    }

    std::cout << "[Keeper] Конструктор копирования, объект "
              << this << '\n';
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper copy(other);
        swap(copy);
    }

    return *this;
}

Keeper::~Keeper() {
    for (int i = 0; i < count_; ++i)
        delete objects_[i];

    delete[] objects_;

    std::cout << "[Keeper] Деструктор, объект "
              << this << '\n';
}

void Keeper::reserve(int capacity) {
    if (capacity <= capacity_)
        return;

    Base** updated = new Base*[capacity]();

    for (int i = 0; i < count_; ++i)
        updated[i] = objects_[i];

    delete[] objects_;

    objects_ = updated;
    capacity_ = capacity;
}

void Keeper::swap(Keeper& other) {
    Base** ptr = objects_;

    objects_ = other.objects_;
    other.objects_ = ptr;

    int n = count_;
    count_ = other.count_;
    other.count_ = n;

    int cap = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = cap;
}

int Keeper::size() const {
    return count_;
}

Base& Keeper::at(int index) {
    if (index < 0 || index >= count_)
        throw std::out_of_range(
            "Объекта с таким номером в Keeper нет."
        );

    return *objects_[index];
}

const Base& Keeper::at(int index) const {
    if (index < 0 || index >= count_)
        throw std::out_of_range(
            "Объекта с таким номером в Keeper нет."
        );

    return *objects_[index];
}

Base& Keeper::get(int index) {
    return at(index);
}

const Base& Keeper::get(int index) const {
    return at(index);
}

void Keeper::set(int index, const Base& object) {
    at(index);

    Base* newObject = object.clone();

    delete objects_[index];
    objects_[index] = newObject;
}

void Keeper::add(const Base& object) {
    if (count_ == INT_MAX)
        throw std::overflow_error(
            "Keeper переполнен."
        );

    if (count_ == capacity_) {
        int next = capacity_ == 0
            ? 2
            : (capacity_ > INT_MAX / 2
                ? INT_MAX
                : capacity_ * 2);

        reserve(next);
    }

    objects_[count_] = object.clone();
    ++count_;
}

void Keeper::remove(int index) {
    at(index);

    delete objects_[index];

    for (int i = index; i < count_ - 1; ++i)
        objects_[i] = objects_[i + 1];

    --count_;
    objects_[count_] = nullptr;
}

void Keeper::duplicate(int index) {
    add(at(index));
}

void Keeper::print(std::ostream& out) const {
    if (count_ == 0) {
        out << "Keeper пуст.\n";
        return;
    }

    for (int i = 0; i < count_; ++i) {
        out << i + 1 << ". "
            << *objects_[i]
            << " (элементов: "
            << objects_[i]->size() << ")\n";
    }
}

void Keeper::save(const std::string& filename) const {
    std::ofstream out(filename.c_str());

    if (!out)
        throw std::runtime_error(
            "Не удалось открыть файл для записи."
        );

    out << "QUEUE_KEEPER_V1\n" << count_ << '\n';

    for (int i = 0; i < count_; ++i) {
        out << objects_[i]->type() << ' ';
        objects_[i]->saveNumbers(out);
    }

    out.close();

    if (!out)
        throw std::runtime_error(
            "Ошибка сохранения файла."
        );
}

void Keeper::load(const std::string& filename) {
    std::ifstream in(filename.c_str());

    if (!in)
        throw std::runtime_error(
            "Не удалось открыть файл для чтения."
        );

    std::string signature;

    if (!(in >> signature) ||
        signature != "QUEUE_KEEPER_V1") {
        throw std::runtime_error(
            "Файл имеет неподдерживаемый формат."
        );
    }

    long long amount;

    if (!(in >> amount) || amount < 0 || amount > INT_MAX)
        throw std::runtime_error(
            "Некорректное количество объектов в файле."
        );

    Keeper loaded;

    for (long long i = 0; i < amount; ++i) {
        int type;

        if (!(in >> type))
            throw std::runtime_error(
                "Не удалось прочитать тип объекта."
            );

        if (type == 1) {
            List object;
            object.loadNumbers(in);
            loaded.add(object);
        }
        else if (type == 2) {
            Deque object;
            object.loadNumbers(in);
            loaded.add(object);
        }
        else if (type == 3) {
            Stack object;
            object.loadNumbers(in);
            loaded.add(object);
        }
        else {
            throw std::runtime_error(
                "В файле указан неизвестный тип объекта."
            );
        }
    }

    std::string extra;

    if (in >> extra)
        throw std::runtime_error(
            "В конце файла обнаружены лишние данные."
        );

    if (!in.eof())
        throw std::runtime_error(
            "Ошибка чтения файла."
        );

    swap(loaded);
}
