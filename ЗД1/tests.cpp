#include "tests.hpp"
#include "scheduler.hpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static void runCase(const string& title, const string& inputDesc, const vector<string>& tasks, const vector<pair<string, string>>& deps) {
    cout << "\n[" << title << "]" << endl;
    cout << "Ввод: " << inputDesc << endl;
    ScheduleResult res = checkTaskSchedule(tasks, deps);
    printResult(res);
}

void runTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 1 (Стек). Вариант 5" << endl;
    cout << " Тема: Проверка порядка выполнения задач" << endl;
    cout << "============================================================" << endl;

    runCase(
        "Тест 1 - Пример 1 из задания",
        "задачи = ['A', 'B', 'C'], зависимости = [('A', 'B'), ('B','C')]",
        {"A", "B", "C"},
        {{"A", "B"}, {"B", "C"}}
    );

    runCase(
        "Тест 2 - Пример 2 из задания",
        "задачи = ['A', 'B', 'C', 'D'], зависимости = [('A', 'B'), ('A', 'D'), ('B','C'), ('C','A')]",
        {"A", "B", "C", "D"},
        {{"A", "B"}, {"A", "D"}, {"B", "C"}, {"C", "A"}}
    );

    runCase(
        "Тест 3 - Независимые задачи",
        "задачи = ['X', 'Y', 'Z'], зависимости = []",
        {"X", "Y", "Z"},
        {}
    );

    runCase(
        "Тест 4 - Разветвленный граф зависимостей",
        "сборка и развертывание проекта",
        {"Init", "Build", "Lint", "Test", "Deploy"},
        {{"Build", "Init"}, {"Lint", "Init"}, {"Test", "Build"}, {"Test", "Lint"}, {"Deploy", "Test"}}
    );

    runCase(
        "Тест 5 - Взаимная блокировка двух задач",
        "Task1 зависит от Task2, Task2 зависит от Task1",
        {"Task1", "Task2"},
        {{"Task1", "Task2"}, {"Task2", "Task1"}}
    );
}
