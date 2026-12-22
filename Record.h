#ifndef RECORD_H
#define RECORD_H
#include <string>
using namespace std;

class Record {
private:
    string name;
    int value;

public:
    // Конструктор
    Record(string n = "", int v = 0) {
        name = n;
        value = v;
    }
    // Конструктор копирования
    Record(const Record& tmp) {
        name = tmp.name;
        value = tmp.value;
    }
    // Оператор присваивания
    Record& operator=(const Record& tmp) {
        name = tmp.name;
        value = tmp.value;
        return *this;
    }
    // Деструктор
    ~Record() {}

    int GetValue() const {
        return value;
    }

    void SetValue(int v) {
        value = v;
    }

    string GetName() const {
        return name;
    }
};
#endif