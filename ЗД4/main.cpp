#include "interactive.hpp"
#include "matcher.hpp"
#include "tests.hpp"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--test" || arg == "-t") {
            runTests();
            return 0;
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (argc >= 3) {
            string text = argv[1];
            string pattern = argv[2];
            bool res = isMatch(text, pattern);
            cout << "Последовательность \"" << text << "\" "
                 << (res ? "соответствует" : "не соответствует")
                 << " шаблону \"" << pattern << "\"." << endl;
            return 0;
        }
    }

    runMenu();
    return 0;
}
