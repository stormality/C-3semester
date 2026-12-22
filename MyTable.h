#ifndef MYTABLE_H
#define MYTABLE_H
#include "Record.h"
#include "MyStack.h"

class MyTable {
private:
    Record* mem;
    int count;
    int size;

public:
    // Конструктор
    MyTable(int tsize = 20) {
        size = tsize;
        count = 0;
        mem = new Record[size];
    }

    // Конструктор копирования
    MyTable(const MyTable& tmp) {
        size = tmp.size;
        count = tmp.count;
        mem = new Record[size];

        for (int i = 0; i < count; i++) {
            mem[i] = tmp.mem[i];
        }
    }

    // Деструктор
    ~MyTable() {
        delete[] mem;
    }

    // Оператор присваивания
    MyTable& operator=(const MyTable& tmp) {
        if (this != &tmp) {
            delete[] mem;

            size = tmp.size;
            count = tmp.count;
            mem = new Record[size];

            for (int i = 0; i < count; i++) {
                mem[i] = tmp.mem[i];
            }
        }

        return *this;
    }

    // Поиск номера записи по имени
    int GetNumber(string key) const {
        for (int i = 0; i < count; i++) {
            if (mem[i].GetName() == key) {
                return i;
            }
        }

        return -1;
    }

    // Поиск значения по имени
    int FindValue(string key) const {
        int l = GetNumber(key);

        if (l >= 0) {
            return mem[l].GetValue();
        }

        return 0;
    }

    int GetCount() {
        return count;
    }

    // Добавление записи
    void Add(Record tmp) {
        int l = GetNumber(tmp.GetName());

        // Если запись уже существует
        if (l >= 0) {
            mem[l] = tmp;
        }
        else {
            // Если массив заполнен
            if (count == size) {
                size *= 2;

                Record* newMem = new Record[size];

                for (int i = 0; i < count; i++) {
                    newMem[i] = mem[i];
                }

                delete[] mem;
                mem = newMem;
            }

            mem[count++] = tmp;
        }
    }

    // Оператор индексации
    Record operator[](int number) const {
        if (number >= 0 && number < count) {
            return mem[number];
        }

        return Record();
    }

    // Проверка заполненности
    bool IsFull() const {
        return count == size;
    }

    // Проверка пустоты
    bool IsEmpty() const {
        return count == 0;
    }

    // Оператор присваивания из MyStack
    template <typename T>
    MyTable& operator=(const MyStack<T>& tmp) {
        delete[] mem;

        size = 20;
        count = 0;
        mem = new Record[size];

        return *this;
    }

    void Del(string name) {
        int l = GetNumber(name);

        // Если запись уже существует
        if (l >= 0) {
            mem[l] = mem[--count];
        }
    }
};
#endif