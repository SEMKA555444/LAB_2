#include "interactive.hpp"
#include "scheduler.hpp"
#include "tests.hpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            cout << "Использование:" << endl;
            cout << "  " << argv[0] << "                  # Интерактивное меню" << endl;
            cout << "  " << argv[0] << " --test           # Запуск встроенных тестов" << endl;
            cout << "  " << argv[0] << " --interactive    # Консольный ввод" << endl;
            cout << "  " << argv[0] << " --input \"...\"    # Ввод строки задания" << endl;
            return 0;
        }
        if (arg == "--test" || arg == "-t") {
            runTests();
            return 0;
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (arg == "--input" && argc > 2) {
            string raw;
            for (int i = 2; i < argc; ++i) {
                if (i > 2) raw += " ";
                raw += argv[i];
            }
            vector<string> tasks;
            vector<pair<string, string>> deps;
            if (parseInput(raw, tasks, deps)) {
                ScheduleResult res = checkTaskSchedule(tasks, deps);
                printResult(res);
                return 0;
            }
            cerr << "Ошибка парсинга входных данных." << endl;
            return 1;
        }
    }

    runMenu();
    return 0;
}
