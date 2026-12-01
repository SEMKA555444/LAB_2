#include "analysis.hpp"
#include "interactive.hpp"
#include "tests.hpp"
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--test" || arg == "-t") {
            runEmpiricalAnalysis();
            runIsomorphicTests();
            return 0;
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (argc >= 3) {
            testIsomorphic(argv[1], argv[2]);
            return 0;
        }
    }

    runMenu();
    return 0;
}
