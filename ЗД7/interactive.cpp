#include "interactive.hpp"
#include "data_structures/LRUCache.hpp"
#include "lru_runner.hpp"
#include "tests.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void runInteractive() {
    cout << "\n--- Консольный ввод (Задание 7: LRU кэш, Вариант 1) ---" << endl;
    cout << "Введите емкость кэша (cap): ";

    string capLine;
    if (!getline(cin, capLine) || capLine.empty()) return;
    int cap = 2;
    try {
        cap = stoi(capLine);
    } catch (...) {
        cout << "Некорректная емкость." << endl;
        return;
    }

    LRUCache cache;
    initLRU(&cache, cap);

    cout << "Команды: SET <key> <val>, GET <key>, PRINT, EXIT" << endl;
    string line;
    while (true) {
        cout << "lru> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        vector<string> tokens = splitWords(line);
        if (tokens.empty()) continue;
        if (tokens[0] == "EXIT" || tokens[0] == "exit" || tokens[0] == "0") break;

        size_t i = 0;
        while (i < tokens.size()) {
            string cmd = tokens[i++];
            if ((cmd == "SET" || cmd == "set") && i + 1 < tokens.size()) {
                try {
                    int k = stoi(tokens[i++]);
                    int v = stoi(tokens[i++]);
                    lruSet(&cache, k, v);
                    printLRUState(&cache);
                } catch (...) {
                    cout << "Ошибка: ожидаются целые числа для SET." << endl;
                }
            } else if ((cmd == "GET" || cmd == "get") && i < tokens.size()) {
                try {
                    int k = stoi(tokens[i++]);
                    int v = lruGet(&cache, k);
                    cout << "Вывод: " << v << endl;
                    printLRUState(&cache);
                } catch (...) {
                    cout << "Ошибка: ожидается целое число для GET." << endl;
                }
            } else if (cmd == "PRINT" || cmd == "print") {
                printLRUState(&cache);
            } else {
                cout << "Неизвестная или неполная команда." << endl;
                break;
            }
        }
    }

    destroyLRU(&cache);
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 7. LRU кэш (Вариант 1)" << endl;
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
