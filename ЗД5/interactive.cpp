#include "interactive.hpp"
#include "bst.hpp"
#include "tests.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

void runInteractive() {
    cout << "\n--- Консольный ввод (Задание 5: Двоичное дерево, Вариант 6) ---" << endl;
    cout << "Введите целые числа через пробел, оканчивающиеся 0 (например: 7 3 2 1 9 5 4 6 8 0):" << endl;
    cout << "> ";

    vector<int> nums;
    string line;
    bool gotZero = false;

    while (!gotZero && getline(cin, line)) {
        stringstream ss(line);
        int val = 0;
        while (ss >> val) {
            nums.push_back(val);
            if (val == 0) {
                gotZero = true;
                break;
            }
        }
        if (nums.empty() && line.empty()) break;
        if (!gotZero) cout << "> ";
    }

    if (nums.empty() || (nums.size() == 1 && nums[0] == 0)) {
        cout << "Последовательность пуста." << endl;
        return;
    }

    CompleteBinaryTree tree;
    initTree(&tree);
    vector<int> leaves = processTreeLeaves(nums, &tree);

    cout << "Структура построенного дерева:" << endl;
    printTree(&tree);
    printLeavesResult(leaves);

    destroyTree(&tree);
}

void runMenu() {
    while (true) {
        cout << "\n========================================" << endl;
        cout << " Задание 5. Двоичное дерево (Вариант 6)" << endl;
        cout << "========================================" << endl;
        cout << " 1 - Запустить встроенные тесты" << endl;
        cout << " 2 - Ввести числа с консоли" << endl;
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
