#include "interactive.hpp"
#include "analysis.hpp"
#include "data_structures/HashTable.hpp"
#include "isomorphic.hpp"
#include "tests.hpp"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

static void runIsomorphicInteractive() {
    string a, b;
    cout << "Введите первую строку: ";
    if (!getline(cin, a)) return;
    cout << "Введите вторую строку: ";
    if (!getline(cin, b)) return;
    testIsomorphic(a, b);
}

static void runHashTableInteractive() {
    cout << "Выберите метод разрешения коллизий (1 - Линейное апробирование, 2 - Двойное хеширование): ";
    string mode;
    if (!getline(cin, mode)) return;
    bool useDouble = (mode == "2");

    HashTable<string, string> ht;
    initTable(&ht, 101, useDouble);

    cout << "Команды: INSERT <key> <val>, FIND <key>, DEL <key>, EXIT" << endl;
    string line;
    while (true) {
        cout << "ht> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        stringstream ss(line);
        string cmd;
        ss >> cmd;
        if (cmd == "EXIT" || cmd == "exit" || cmd == "0") break;

        if (cmd == "INSERT" || cmd == "insert") {
            string k, v;
            if (ss >> k >> v) {
                cout << (insertTable(&ht, k, v) ? "OK" : "FULL") << endl;
            } else {
                cout << "Использование: INSERT <key> <val>" << endl;
            }
        } else if (cmd == "FIND" || cmd == "find") {
            string k, v;
            if (ss >> k) {
                if (findTable(&ht, k, v)) {
                    cout << "Найдено: " << v << endl;
                } else {
                    cout << "Не найдено" << endl;
                }
            }
        } else if (cmd == "DEL" || cmd == "del") {
            string k;
            if (ss >> k) {
                cout << (removeTable(&ht, k) ? "Удалено" : "Не найдено") << endl;
            }
        } else {
            cout << "Неизвестная команда." << endl;
        }
    }

    destroyTable(&ht);
}

void runInteractive() {
    while (true) {
        cout << "\n--- Консольный ввод (Задание 6: Хеш-таблица) ---" << endl;
        cout << " 1 - Проверить две строки на изоморфность (6.2)" << endl;
        cout << " 2 - Работа с хеш-таблицей (LP / DH) (6.1)" << endl;
        cout << " 0 - Назад" << endl;
        cout << "Выберите пункт: ";

        string choice;
        if (!getline(cin, choice)) break;
        if (choice == "1") {
            runIsomorphicInteractive();
        } else if (choice == "2") {
            runHashTableInteractive();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор." << endl;
        }
    }
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 6. Хеш-таблица (6.1: 1, 6.2: 6)" << endl;
        cout << "========================================" << endl;
        cout << " 1 - Запустить анализ и тесты" << endl;
        cout << " 2 - Ввести данные с консоли" << endl;
        cout << " 0 - Выход" << endl;
        cout << "Выберите режим: ";

        string choice;
        if (!getline(cin, choice)) break;
        if (choice == "1") {
            runEmpiricalAnalysis();
            runIsomorphicTests();
        } else if (choice == "2") {
            runInteractive();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор." << endl;
        }
    }
}
