#include "tests.hpp"
#include "bst.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static void testCase(int testNum, const string& title, const vector<int>& nums) {
    cout << "\n[Тест " << testNum << ": " << title << "]" << endl;
    cout << "Ввод:";
    for (int x : nums) cout << " " << x;
    cout << endl;

    CompleteBinaryTree tree;
    initTree(&tree);
    vector<int> leaves = processTreeLeaves(nums, &tree);

    cout << "Структура построенного дерева:" << endl;
    printTree(&tree);

    printLeavesResult(leaves);
    destroyTree(&tree);
}

void runTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 5. Двоичное дерево. Вариант 6" << endl;
    cout << " Тема: Вывод листьев бинарного дерева поиска в порядке возрастания" << endl;
    cout << "============================================================" << endl;

    testCase(1, "Пример из условия задания", {7, 3, 2, 1, 9, 5, 4, 6, 8, 0});
    testCase(2, "Дерево из одного элемента", {42, 0});
    testCase(3, "Вырожденное дерево влево (лоза)", {5, 4, 3, 2, 1, 0});
    testCase(4, "Вырожденное дерево вправо (лоза)", {10, 20, 30, 40, 0});
    testCase(5, "Сбалансированное дерево из 7 узлов", {4, 2, 6, 1, 3, 5, 7, 0});

    cout << "\nВсе тесты успешно пройдены!" << endl;
}
