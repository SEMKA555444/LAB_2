#include "interactive.hpp"
#include "matcher.hpp"
#include "tests.hpp"
#include <iostream>
#include <string>

using namespace std;

void runInteractive() {
    cout << "\n--- Консольный ввод (Задание 4: Массив, Вариант 3) ---" << endl;
    cout << "Введите строку и шаблон с '?' и '*' (для выхода введите /exit)" << endl;

    string text;
    string pattern;

    while (true) {
        cout << "Строка> ";
        if (!getline(cin, text)) break;
        if (text == "/exit") break;

        cout << "Шаблон> ";
        if (!getline(cin, pattern)) break;
        if (pattern == "/exit") break;

        bool res = isMatch(text, pattern);
        cout << "Последовательность \"" << text << "\" "
             << (res ? "соответствует" : "не соответствует")
             << " шаблону \"" << pattern << "\"." << endl;
    }
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 4. Массив (Вариант 3)" << endl;
        cout << "========================================" << endl;
        cout << " 1 - Запустить встроенные тесты" << endl;
        cout << " 2 - Ввести данные с консоли" << endl;
        cout << " 0 - Выход" << endl;
        cout << "Выберите режим: ";

        string choice;
        if (!getline(cin, choice)) break;
        if (choice == "1") {
            runTests();
        } else if (choice == "2") {
            runInteractive();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор." << endl;
        }
    }
}
