#include "analysis.hpp"
#include "data_structures/HashTable.hpp"
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static int nextPseudoRandom(unsigned int& seed) {
    seed = seed * 1664525u + 1013904223u;
    return static_cast<int>((seed >> 1) % 1000000 + 1);
}

void runEmpiricalAnalysis() {
    cout << "============================================================" << endl;
    cout << " Подзадание 6.1: Эмпирический анализ разрешения коллизий" << endl;
    cout << " Методы: Линейное апробирование (LP) vs Двойное хеширование (DH)" << endl;
    cout << "============================================================" << endl;

    const int TABLE_SIZE = 1009;
    vector<double> targetLoadFactors = {0.25, 0.50, 0.75, 0.90};
    unsigned int seed = 42;

    cout << left << setw(16) << "Коэфф. (alpha)"
         << setw(16) << "Элементов (N)"
         << setw(22) << "LP Ср. проб (Вставка)"
         << setw(22) << "DH Ср. проб (Вставка)"
         << setw(20) << "LP Ср. проб (Поиск)"
         << setw(20) << "DH Ср. проб (Поиск)"
         << endl;
    cout << string(116, '-') << endl;

    for (double alpha : targetLoadFactors) {
        int n = static_cast<int>(TABLE_SIZE * alpha);

        HashTable<int, int> lp;
        HashTable<int, int> dh;
        initTable(&lp, TABLE_SIZE, false);
        initTable(&dh, TABLE_SIZE, true);

        vector<int> insertedKeys;
        insertedKeys.reserve(n);

        while (static_cast<int>(insertedKeys.size()) < n) {
            int key = nextPseudoRandom(seed);
            if (!containsTable(&lp, key)) {
                insertTable(&lp, key, key * 2);
                insertTable(&dh, key, key * 2);
                insertedKeys.push_back(key);
            }
        }

        double lpAvgInsertProbes = static_cast<double>(lp.totalInsertProbes) / n;
        double dhAvgInsertProbes = static_cast<double>(dh.totalInsertProbes) / n;

        lp.totalFindProbes = 0;
        dh.totalFindProbes = 0;
        int dummyVal = 0;
        for (int k : insertedKeys) {
            findTable(&lp, k, dummyVal);
            findTable(&dh, k, dummyVal);
        }

        double lpAvgFindProbes = static_cast<double>(lp.totalFindProbes) / n;
        double dhAvgFindProbes = static_cast<double>(dh.totalFindProbes) / n;

        cout << left << setw(16) << fixed << setprecision(2) << alpha
             << setw(16) << n
             << setw(22) << fixed << setprecision(3) << lpAvgInsertProbes
             << setw(22) << fixed << setprecision(3) << dhAvgInsertProbes
             << setw(20) << fixed << setprecision(3) << lpAvgFindProbes
             << setw(20) << fixed << setprecision(3) << dhAvgFindProbes
             << endl;

        destroyTable(&lp);
        destroyTable(&dh);
    }

    cout << "\n[Теоретическое резюме анализа]:" << endl;
    cout << "1. Линейное апробирование (Linear Probing):" << endl;
    cout << "   + Простота реализации, превосходная локальность данных в кэше CPU." << endl;
    cout << "   - Подвержено первичной кластеризации (primary clustering): длинные блоки занятых ячеек" << endl;
    cout << "     резко увеличивают число коллизий при alpha > 0.7." << endl;
    cout << "2. Двойное хеширование (Double Hashing):" << endl;
    cout << "   + Практически исключает как первичную, так и вторичную кластеризацию." << endl;
    cout << "   + Число проб значительно ниже при высоких коэффициентах заполнения (alpha -> 0.9)." << endl;
    cout << "   - Требует вычисления второй хеш-функции; менее эффективно использует кэш CPU из-за непоследовательных шагов." << endl;
}
