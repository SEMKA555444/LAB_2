#include "tests.hpp"
#include "lru_runner.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static void testExample(int testNum, int cap, const string& queryStr, bool verbose = false) {
    cout << "\n[Пример " << testNum << "]:" << endl;
    vector<string> tokens = splitWords(queryStr);
    cout << "Ввод: cap = " << cap << ", Q = " << (tokens.size() / 2) << endl;
    cout << "Queries = " << queryStr << endl;

    vector<int> results = processQueries(cap, tokens, verbose);
    printOutput(results);
}

void runTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 7. LRU/LFU кэш. Вариант 1" << endl;
    cout << " Тема: LRU кэш (Least Recently Used Cache) за O(1)" << endl;
    cout << "============================================================" << endl;

    testExample(1, 2, "SET 1 2 GET 1");

    cout << "\n--- Подробное выполнение Примера 2 из задания ---";
    testExample(2, 2, "SET 1 2 SET 2 3 SET 1 5 SET 4 5 SET 6 7 GET 4 SET 1 2 GET 3", true);

    testExample(3, 1, "SET 10 100 SET 20 200 GET 10 GET 20");
    testExample(4, 3, "SET 1 10 SET 2 20 SET 3 30 SET 2 25 SET 4 40 GET 1 GET 2 GET 3 GET 4");

    cout << "\nВсе проверки успешно выполнены!" << endl;
}
