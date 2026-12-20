#include <iostream>
#include "translator.h"
using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    string expr = "a + b * (c - d)";
    cout << "Выражение:  " << expr << endl;
    cout << "Постфикс:   " << Translator::ToRPN(expr) << endl;

    map<char,int> vars = {{'a',1},{'b',2},{'c',5},{'d',3}};
    cout << "a=1 b=2 c=5 d=3" << endl;
    cout << "Значение:   " << Translator::Evaluate(expr, vars) << endl;
    return 0;
}
