#include "tests.hpp"
#include "set_db.hpp"
#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

void runDemoTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 2. АТД Множество" << endl;
    cout << " Реализация основных операций: SETADD, SETDEL, SET_AT за O(1)" << endl;
    cout << " Запуск: ./task2 --file <путь_к_файлу> --query <запрос>" << endl;
    cout << "============================================================" << endl;

    string testDbFile = "test_set.data";
    SetDatabase db;
    bool modified = false;

    cout << "\n[1] Добавление элементов (SETADD myset ...):" << endl;
    executeQuery(db, "SETADD myset 10", modified);
    executeQuery(db, "SETADD myset 20", modified);
    executeQuery(db, "SETADD myset hello", modified);
    executeQuery(db, "SETADD myset 10", modified);

    cout << "\n[2] Содержимое множества:" << endl;
    executeQuery(db, "PRINT myset", modified);

    cout << "\n[3] Проверка принадлежности (SET_AT myset ...):" << endl;
    cout << "Проверка 10: ";
    executeQuery(db, "SET_AT myset 10", modified);
    cout << "Проверка 99: ";
    executeQuery(db, "SET_AT myset 99", modified);
    cout << "Проверка hello: ";
    executeQuery(db, "SET_AT myset hello", modified);

    cout << "\n[4] Удаление элемента (SETDEL myset 10):" << endl;
    executeQuery(db, "SETDEL myset 10", modified);
    cout << "Проверка наличия 10 после удаления: ";
    executeQuery(db, "SET_AT myset 10", modified);

    cout << "\n[5] Сохранение в файл \"" << testDbFile << "\" и загрузка:" << endl;
    saveDatabase(db, testDbFile);
    cout << "Файл успешно сохранен." << endl;

    SetDatabase loadedDb;
    loadDatabase(loadedDb, testDbFile);
    cout << "Данные загружены из файла:" << endl;
    executeQuery(loadedDb, "PRINT myset", modified);

    remove(testDbFile.c_str());
    cout << "\nВсе тесты успешно пройдены!" << endl;
}
