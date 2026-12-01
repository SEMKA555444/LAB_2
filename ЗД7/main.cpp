#include "interactive.hpp"
#include "lru_runner.hpp"
#include "tests.hpp"
#include <string>
#include <vector>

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
            int cap = stoi(argv[1]);
            string queryStr;
            for (int i = 2; i < argc; ++i) {
                if (i > 2) queryStr += " ";
                queryStr += argv[i];
            }
            vector<string> tokens = splitWords(queryStr);
            vector<int> results = processQueries(cap, tokens, false);
            printOutput(results);
            return 0;
        }
    }

    runMenu();
    return 0;
}
