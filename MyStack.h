#ifndef MYSTACK_H
#define MYSTACK_H
template <typename T>
class MyStack {
private:
    T* mem;
    int size;
    int count;

public:
    // Конструктор
    MyStack(int tsize = 20) {
        size = tsize;
        count = 0;
        mem = new T[size];
    }

    // Конструктор копирования
    MyStack(const MyStack& tmp) {
        size = tmp.size;
        count = tmp.count;
        mem = new T[size];
        for (int i = 0; i < count; i++) {
            mem[i] = tmp.mem[i];
        }
    }

    // Оператор присваивания
    MyStack& operator=(MyStack tmp) {
        if(size != tmp.size) {
            if(size != 0) {
                delete[] mem;
            }
            size = tmp.size;
            mem = new T[size];
        }
        count = tmp.count;
        for(int i = 0; i < count; i++) {
            mem[i] = tmp.mem[i];
        }

        return *this;
    }

    // Деструктор
    ~MyStack() {
        delete[] mem;
    }

    // Добавление элемента
    void push(const T& t) {
        mem[count++] = t;
    }

    // Извлечение элемента
    T pop() {
        return mem[--count];
    }

    // Просмотр верхнего элемента
    T& top() {
        return mem[count - 1];
    }

    // Проверка пустоты
    bool IsEmpty() const {
        return count == 0; // 1 - пустой
    }

    // Проверка заполненности
    bool IsFull() const {
        return count == size; // 1 - полный
    }
};
#endif