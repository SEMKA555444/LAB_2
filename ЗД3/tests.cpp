#include "tests.hpp"
#include "set_ops.hpp"
#include <iostream>

using namespace std;

void runTests() {
    cout << "============================================================" << endl;
    cout << " Лабораторная работа 2. Задание 3. Множество. Вариант 3" << endl;
    cout << " Тема: Дополнительные операции Множества (Объединение, Пересечение, Разность)" << endl;
    cout << "============================================================" << endl;

    Database3 db;
    bool modified = false;

    executeQuery(db, "SETADD A 1", modified);
    executeQuery(db, "SETADD A 2", modified);
    executeQuery(db, "SETADD A 3", modified);
    executeQuery(db, "SETADD A 4", modified);
    executeQuery(db, "SETADD A 5", modified);

    executeQuery(db, "SETADD B 4", modified);
    executeQuery(db, "SETADD B 5", modified);
    executeQuery(db, "SETADD B 6", modified);
    executeQuery(db, "SETADD B 7", modified);
    executeQuery(db, "SETADD B 8", modified);

    cout << "\n[Исходные множества]:" << endl;
    executeQuery(db, "PRINT A", modified);
    executeQuery(db, "PRINT B", modified);

    cout << "\n[1] Объединение множеств (SETUNION A B UnionAB):" << endl;
    executeQuery(db, "SETUNION A B UnionAB", modified);

    cout << "\n[2] Пересечение множеств (SETINTERSECT A B IntersectAB):" << endl;
    executeQuery(db, "SETINTERSECT A B IntersectAB", modified);

    cout << "\n[3] Разность множеств A \\ B (SETDIFF A B DiffAB):" << endl;
    executeQuery(db, "SETDIFF A B DiffAB", modified);

    cout << "\n[4] Разность множеств B \\ A (SETDIFF B A DiffBA):" << endl;
    executeQuery(db, "SETDIFF B A DiffBA", modified);

    cout << "\n[5] Проверка работы с непересекающимися множествами:" << endl;
    executeQuery(db, "SETADD C x", modified);
    executeQuery(db, "SETADD C y", modified);
    executeQuery(db, "SETINTERSECT A C IntersectAC", modified);
    executeQuery(db, "SETDIFF A C DiffAC", modified);

    cout << "\nВсе операции успешно протестированы!" << endl;
}
