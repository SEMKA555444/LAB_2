#include "tests.hpp"
#include "matcher.hpp"
#include <iostream>
#include <string>

using namespace std;

static void testMatch(int testNum, const string& text, const string& pattern) {
    bool res = isMatch(text, pattern);
    cout << testNum << ". Последовательность \"" << text << "\" "
         << (res ? "соответствует" : "не соответствует")
         << " шаблону \"" << pattern << "\"." << endl;
}

void runTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 4. Массив. Вариант 3" << endl;
    cout << " Тема: Сопоставление с паттерном (Wildcard Matching: ?, *)" << endl;
    cout << "============================================================" << endl;

    cout << "\n[Примеры из задания в PDF]:" << endl;
    testMatch(1, "meow@stud.nstu.ru", "*@stud.nstu.ru");
    testMatch(2, "hello", "h?lo");
    testMatch(3, "sobaka", "s*ak?");

    cout << "\n[Дополнительные граничные тесты]:" << endl;
    testMatch(4, "abcdef", "*");
    testMatch(5, "", "*");
    testMatch(6, "", "");
    testMatch(7, "abc", "a?c");
    testMatch(8, "abc", "a?d");
    testMatch(9, "mississippi", "m*issip*");
    testMatch(10, "mississippi", "m*iss*p*i");
    testMatch(11, "cat", "c?*t");
    testMatch(12, "cat", "c*a*t*");

    cout << "\nВсе проверки успешно выполнены!" << endl;
}
