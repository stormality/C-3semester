#ifndef POLIZ_H
#define POLIZ_H
#include "Record.h"
#include "MyStack.h"
#include "MyTable.h"

using namespace std;

class Poliz {
private:
    string* Lex;
    int size_Lex;
    int count_Lex;
    string* Pol;
    int size_Pol;
    int count_Pol;
    MyStack<Record> zapis;
    MyTable priority_table;
    MyTable var_table;

    void make_Lex(string str, string* L, int &cnt_Lex) {
        string s = "+-*/^()";
        L[0] = "";
        int k = 0;
        for (int i = 0; i < str.size(); i++) {
            int p = s.find(str[i]);
            if (str[i] == ' ') {
                if (L[k].size() > 0) {
                    L[++k] = "";
                }
            }
            else if (p >= 0) {
                if (L[k].size() > 0) {
                    k++;
                }
                L[k] = str[i];
                L[++k] = "";
            }
            else {
                L[k] = L[k] + str[i];
            }
        }

        if (L[k].size() > 0) {
            k++;
        }

        cnt_Lex = k;
    }

    void make_ptable() {
        priority_table = MyTable(5);
        priority_table.Add(Record("+", 1));
        priority_table.Add(Record("-", 1));
        priority_table.Add(Record("*", 2));
        priority_table.Add(Record("/", 2));
        priority_table.Add(Record("^", 3));
    }

    void make_left() {
        zapis.push(Record("(", 0));
    }

    void make_right() {
        while (zapis.top().GetName() != "(") {
            Pol[count_Pol++] = zapis.pop().GetName();
        }
        zapis.pop();
    }

    void make_operand(string str) {
        int res = var_table.GetNumber(str);
        if (res == -1) {
            if (str[0] >= '0' && str[0] <= '9') {
                var_table.Add(Record(str, stoi(str)));
            }
            else {
                var_table.Add(Record(str, 0));
            }
        }
        Pol[count_Pol++] = str;
    }

    void make_operation(Record r) {
        while (!zapis.IsEmpty() && r.GetValue() <= zapis.top().GetValue()) // пока стэк не пуст
        {
            Pol[count_Pol++] = zapis.pop().GetName();
        }
        zapis.push(r);
    }

    void make_end() {
        while (!zapis.IsEmpty()) {
            Pol[count_Pol++] = zapis.pop().GetName();
        }
    }

    void make_Poliz() {
        count_Pol = 0;
        for (int i = 0; i < count_Lex; i++) {
            string a = Lex[i];
            if (Lex[i] == "(") {
                make_left();
            }
            else {
                if (Lex[i] == ")") {
                    make_right();
                }
                else {
                    int res = priority_table.GetNumber(Lex[i]);
                    if (res >= 0) {
                        make_operation(priority_table[res]);
                    }
                    else {
                        string tm = Lex[i];
                        make_operand(Lex[i]);
                    }
                }
            }
        }
        make_end();
    }


public:
    Poliz(string s_tmp = "") {
        count_Lex = 0;
        count_Pol = 0;
        size_Pol = s_tmp.size();
        size_Lex = s_tmp.size();

        make_ptable();
        var_table = MyTable();
        Lex = new string[size_Lex+1];
        Pol = new string[size_Pol+1];
        zapis = MyStack<Record>();
        make_Lex(s_tmp, Lex, count_Lex);


        make_Poliz();
    }


    Poliz(const Poliz& tmp) {
        var_table = tmp.var_table;
        count_Pol = tmp.count_Pol;
        size_Pol = tmp.size_Pol;
        Pol = new string[size_Pol+1];

        for (int i = 0; i < count_Pol; i++) {
            Pol[i] = tmp.Pol[i];
        }

        Lex = new string[1];
    }

    Poliz& operator= (Poliz tmp) {
        if (size_Pol != tmp.size_Pol) {
            if (size_Pol != 0) {
                delete[] Pol;
            }
            size_Pol = tmp.size_Pol;
            Pol = new string[size_Pol+1];
        }
        count_Pol = tmp.count_Pol;

        for (int i = 0; i < count_Pol; i++) {
            Pol[i] = tmp.Pol[i];
        }

        if (Lex != nullptr) {
            delete[] Lex;
        }

        Lex = new string[1];

        var_table = tmp.var_table;
        return *this;
    }

    ~Poliz() {
        delete[] Pol;
        delete[] Lex;

    }

    string get_Poliz() {
        string str = "";
        for (int i = 0; i < count_Pol; i++) {
            str += " " + Pol[i];
        }
        return str;
    }

    int getCountPoliz() {
        return count_Pol;
    }

    string operator[](int numb) {
        if (numb >= 0 && numb < count_Pol) {
            return Pol[numb];
        }
        else {
            return "";
        }
    }

    MyTable& getTableVar() {
        return var_table;
    }
};
#endif