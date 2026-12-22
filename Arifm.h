#include <cmath>
#include "Poliz.h"
using namespace std;

class Arifm {
private:
    Poliz arf;
public:
    // Конструктор
    Arifm(string s = "") {
        arf = Poliz(s);
    }

    // Конструктор копирования
    Arifm(const Arifm& tmp) {
        arf = tmp.arf;
    }

    // Оператор присваивания
    Arifm& operator=(const Arifm& tmp) {
        if (this != &tmp) {
            arf = tmp.arf;
        }
        return *this;
    }

    // Деструктор
    ~Arifm() {}

    // Получение объекта
    Poliz GetArf() {
        return arf;
    }


    int Calculate() {
        MyStack<int> st;
        string n = "+-*/^";

        int left = 0, right = 0;

        for (int i = 0; i < arf.getCountPoliz(); i++) {

            int l = n.find(arf[i][0]);

            if (l < 0 || arf[i].size() != 1) {
                MyTable vars = arf.getTableVar();

                int index = vars.GetNumber(arf[i]);
                st.push(vars[index].GetValue());
            }
            else {
                right = st.pop();
                left = st.pop();

                if (arf[i] == "+") {
                    st.push(left + right);
                }
                else if (arf[i] == "-") {
                    st.push(left - right);
                }
                else if (arf[i] == "*") {
                    st.push(left * right);
                }
                else if (arf[i] == "/") {
                    st.push(left / right);
                }
                else if (arf[i] == "^") {
                    st.push(pow(left, right));
                }
            }
        }

        return st.pop();
    }

};