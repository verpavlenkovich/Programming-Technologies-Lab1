
#include <windows.h>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

#include "Keeper.h"
#include "List.h"
#include "Deque.h"
#include "Stack.h"

using namespace std;

int readInt(const string& prompt) {
    cout << prompt;

    string line;

    if (!getline(cin, line))
        throw runtime_error("Ввод данных завершён.");

    istringstream input(line);
    int value;
    char extra;

    if (!(input >> value) || (input >> extra))
        throw invalid_argument(
            "Введите одно целое число без других символов."
        );

    return value;
}

int readIndex(int count, bool allowEnd = false) {
    int number = readInt("Номер элемента (начиная с 1): ");

    if (number < 1 ||
        static_cast<long long>(number) >
        static_cast<long long>(count) + (allowEnd ? 1 : 0))
        throw out_of_range("Такого номера элемента нет.");

    return number - 1;
}

int selectObject(const Keeper& keeper) {
    if (keeper.size() == 0)
        throw underflow_error("В Keeper пока нет объектов.");

    keeper.print(cout);

    int number = readInt("Номер объекта: ");

    if (number < 1 || number > keeper.size())
        throw out_of_range("Объекта с таким номером нет.");

    return number - 1;
}

void putObject(Keeper& keeper, const Base& object,
               bool replacing, int index) {
    if (replacing)
        keeper.set(index, object);
    else
        keeper.add(object);
}

void createOrReplaceObject(Keeper& keeper, bool replacing) {
    int index = -1;

    if (replacing)
        index = selectObject(keeper);

    cout << "\nВЫБОР ТИПА КОНТЕЙНЕРА\n";
    cout << "1. Список\n";
    cout << "2. Дек\n";
    cout << "3. Стек\n";

    int kind = readInt("Ваш выбор: ");

    if (kind < 1 || kind > 3)
        throw invalid_argument("Неизвестный тип контейнера.");

    cout << "\nСПОСОБ СОЗДАНИЯ\n";
    cout << "1. Создать пустой контейнер\n";
    cout << "2. Создать контейнер с первым числом\n";

    int mode = readInt("Ваш выбор: ");

    if (mode != 1 && mode != 2)
        throw invalid_argument("Выберите 1 или 2.");

    int number = 0;

    if (mode == 2)
        number = readInt("Введите первое число: ");

    if (kind == 1) {
        if (mode == 1) {
            List object;
            putObject(keeper, object, replacing, index);
        }
        else {
            List object(number);
            putObject(keeper, object, replacing, index);
        }
    }
    else if (kind == 2) {
        if (mode == 1) {
            Deque object;
            putObject(keeper, object, replacing, index);
        }
        else {
            Deque object(number);
            putObject(keeper, object, replacing, index);
        }
    }
    else {
        if (mode == 1) {
            Stack object;
            putObject(keeper, object, replacing, index);
        }
        else {
            Stack object(number);
            putObject(keeper, object, replacing, index);
        }
    }

    if (replacing)
        cout << "Контейнер успешно заменён.\n";
    else
        cout << "Контейнер успешно создан.\n";
}

void editList(List& object) {
    while (true) {
        cout << "\nСПИСОК\n";
        cout << "1. Добавить элемент в конец\n";
        cout << "2. Вставить элемент по позиции\n";
        cout << "3. Удалить элемент\n";
        cout << "4. Изменить элемент\n";
        cout << "5. Получить значение элемента\n";
        cout << "6. Показать список\n";
        cout << "0. Вернуться в главное меню\n";

        int command = readInt("Выберите действие: ");

        switch (command) {
            case 0:
                return;

            case 1:
                object.append(readInt("Введите число: "));
                cout << "Элемент добавлен.\n";
                break;

            case 2: {
                int index = readIndex(object.size(), true);
                object.insert(index, readInt("Введите число: "));
                cout << "Элемент вставлен.\n";
                break;
            }

            case 3:
                cout << "Удалён элемент: "
                     << object.erase(readIndex(object.size()))
                     << '\n';
                break;

            case 4: {
                int index = readIndex(object.size());
                object.set(index, readInt("Новое значение: "));
                cout << "Значение изменено.\n";
                break;
            }

            case 5:
                cout << "Значение элемента: "
                     << object.get(readIndex(object.size()))
                     << '\n';
                break;

            case 6:
                cout << object << '\n';
                break;

            default:
                throw invalid_argument(
                    "Неизвестная команда списка."
                );
        }
    }
}

void editDeque(Deque& object) {
    while (true) {
        cout << "\nДЕК\n";
        cout << "1. Добавить элемент в начало\n";
        cout << "2. Добавить элемент в конец\n";
        cout << "3. Удалить первый элемент\n";
        cout << "4. Удалить последний элемент\n";
        cout << "5. Получить первый элемент\n";
        cout << "6. Получить последний элемент\n";
        cout << "7. Изменить первый элемент\n";
        cout << "8. Изменить последний элемент\n";
        cout << "9. Показать дек\n";
        cout << "0. Вернуться в главное меню\n";

        int command = readInt("Выберите действие: ");

        switch (command) {
            case 0:
                return;

            case 1:
                object.pushFront(readInt("Введите число: "));
                cout << "Элемент добавлен в начало.\n";
                break;

            case 2:
                object.pushBack(readInt("Введите число: "));
                cout << "Элемент добавлен в конец.\n";
                break;

            case 3:
                cout << "Удалён элемент: "
                     << object.popFront() << '\n';
                break;

            case 4:
                cout << "Удалён элемент: "
                     << object.popBack() << '\n';
                break;

            case 5:
                cout << "Первый элемент: "
                     << object.getFront() << '\n';
                break;

            case 6:
                cout << "Последний элемент: "
                     << object.getBack() << '\n';
                break;

            case 7:
                object.setFront(readInt("Новое значение: "));
                cout << "Первый элемент изменён.\n";
                break;

            case 8:
                object.setBack(readInt("Новое значение: "));
                cout << "Последний элемент изменён.\n";
                break;

            case 9:
                cout << object << '\n';
                break;

            default:
                throw invalid_argument(
                    "Неизвестная команда дека."
                );
        }
    }
}

void editStack(Stack& object) {
    while (true) {
        cout << "\nСТЕК\n";
        cout << "1. Добавить элемент в стек\n";
        cout << "2. Удалить верхний элемент\n";
        cout << "3. Получить верхний элемент\n";
        cout << "4. Изменить верхний элемент\n";
        cout << "5. Показать стек\n";
        cout << "0. Вернуться в главное меню\n";

        int command = readInt("Выберите действие: ");

        switch (command) {
            case 0:
                return;

            case 1:
                object.push(readInt("Введите число: "));
                cout << "Элемент добавлен в стек.\n";
                break;

            case 2:
                cout << "Удалён элемент: "
                     << object.pop() << '\n';
                break;

            case 3:
                cout << "Верхний элемент: "
                     << object.getTop() << '\n';
                break;

            case 4:
                object.setTop(readInt("Новое значение: "));
                cout << "Верхний элемент изменён.\n";
                break;

            case 5:
                cout << object << '\n';
                break;

            default:
                throw invalid_argument(
                    "Неизвестная команда стека."
                );
        }
    }
}

void editObject(Keeper& keeper) {
    Base& object = keeper.get(selectObject(keeper));

    if (object.type() == 1)
        editList(static_cast<List&>(object));
    else if (object.type() == 2)
        editDeque(static_cast<Deque&>(object));
    else if (object.type() == 3)
        editStack(static_cast<Stack&>(object));
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    try {
        Keeper keeper;

        while (true) {
            try {
                cout << "\nГЛАВНОЕ МЕНЮ\n";
                cout << "1. Создать контейнер\n";
                cout << "2. Показать все контейнеры\n";
                cout << "3. Работать с контейнером\n";
                cout << "4. Удалить контейнер\n";
                cout << "5. Скопировать контейнер\n";
                cout << "6. Сохранить данные в файл\n";
                cout << "7. Загрузить данные из файла\n";
                cout << "8. Заменить контейнер\n";
                cout << "0. Выход из программы\n";

                int command = readInt("Выберите действие: ");

                switch (command) {
                    case 0:
                        cout << "Завершение программы.\n";
                        return 0;

                    case 1:
                        createOrReplaceObject(keeper, false);
                        break;

                    case 2:
                        keeper.print(cout);
                        break;

                    case 3:
                        editObject(keeper);
                        break;

                    case 4: {
                        int index = selectObject(keeper);
                        keeper.remove(index);
                        cout << "Контейнер удалён.\n";
                        break;
                    }

                    case 5: {
                        int index = selectObject(keeper);
                        keeper.duplicate(index);
                        cout << "Копия контейнера создана.\n";
                        break;
                    }

                    case 6:
                    case 7: {
                        cout << "Введите имя файла: ";

                        string filename;

                        if (!getline(cin, filename))
                            throw runtime_error(
                                "Ввод данных завершён."
                            );

                        if (filename.empty())
                            throw invalid_argument(
                                "Имя файла не должно быть пустым."
                            );

                        if (command == 6) {
                            keeper.save(filename);
                            cout << "Данные успешно сохранены.\n";
                        }
                        else {
                            keeper.load(filename);
                            cout << "Данные успешно загружены.\n";
                        }

                        break;
                    }

                    case 8:
                        createOrReplaceObject(keeper, true);
                        break;

                    default:
                        throw invalid_argument(
                            "Неизвестная команда главного меню."
                        );
                }
            }
            catch (const exception& error) {
                cout << "Ошибка: " << error.what() << '\n';

                if (cin.eof())
                    break;
            }
        }
    }
    catch (const exception& error) {
        cerr << "Критическая ошибка: "
             << error.what() << '\n';

        return 1;
    }

    return 0;
}