#include "interactive.hpp"
#include "set_ops.hpp"
#include "tests.hpp"
#include <iostream>
#include <string>

using namespace std;

void runInteractive() {
    cout << "\n--- Консольный ввод (Задание 3: Множество, Вариант 3) ---" << endl;
    cout << "Доступные команды:" << endl;
    cout << "  SETADD <set> <val>                - добавить элемент" << endl;
    cout << "  SETDEL <set> <val>                - удалить элемент" << endl;
    cout << "  SET_AT <set> <val>                - проверить наличие" << endl;
    cout << "  SETUNION <A> <B> <Res>            - объединение множеств" << endl;
    cout << "  SETINTERSECT <A> <B> <Res>        - пересечение множеств" << endl;
    cout << "  SETDIFF <A> <B> <Res>             - разность множеств A \\ B" << endl;
    cout << "  PRINT <set>                       - вывести множество" << endl;
    cout << "  EXIT                              - выход в меню" << endl;

    Database3 db;
    bool modified = false;
    string line;

    while (true) {
        cout << "set3> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;
        string upper = toUpper(line);
        if (upper == "EXIT" || upper == "QUIT" || upper == "0") break;
        executeQuery(db, line, modified);
    }
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 3. Множество (Вариант 3)" << endl;
        cout << "========================================" << endl;
        cout << " 1 - Запустить встроенные тесты" << endl;
        cout << " 2 - Ввести команды с консоли" << endl;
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
