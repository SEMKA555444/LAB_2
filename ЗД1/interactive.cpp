#include "interactive.hpp"
#include "scheduler.hpp"
#include "tests.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

void runInteractive() {
    cout << "\n--- Консольный ввод (Задание 1: Стек, Вариант 5) ---" << endl;
    cout << "Введите задачи через пробел (например: A B C)" << endl;
    cout << "или строку формата: задачи = ['A', 'B'], зависимости = [('A', 'B')]" << endl;
    cout << "> ";

    string line;
    if (!getline(cin, line)) return;
    if (line.empty()) return;

    vector<string> tasks;
    vector<pair<string, string>> deps;

    if (line.find("задачи") != string::npos || line.find("зависимости") != string::npos) {
        if (!parseInput(line, tasks, deps)) {
            cout << "Не удалось распознать входные данные." << endl;
            return;
        }
    } else {
        stringstream ss(line);
        string t;
        while (ss >> t) tasks.push_back(t);

        cout << "Введите зависимости в формате <Задача> <От_кого_зависит> (пустая строка - завершить):" << endl;
        while (true) {
            cout << "dep> ";
            string depLine;
            if (!getline(cin, depLine) || depLine.empty()) break;
            stringstream dss(depLine);
            string a, b;
            if (dss >> a >> b) {
                deps.push_back({a, b});
            } else {
                cout << "Ожидается пара задач через пробел." << endl;
            }
        }
    }

    ScheduleResult res = checkTaskSchedule(tasks, deps);
    printResult(res);
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 1. Стек (Вариант 5)" << endl;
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
