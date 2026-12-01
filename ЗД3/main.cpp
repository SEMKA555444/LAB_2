#include "interactive.hpp"
#include "set_ops.hpp"
#include "tests.hpp"
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    string filename;
    string query;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--test" || arg == "-t") {
            runTests();
            return 0;
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (arg == "--file" && i + 1 < argc) {
            filename = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (!filename.empty() && !query.empty()) {
        Database3 db;
        loadDatabase(db, filename);
        bool modified = false;
        bool ok = executeQuery(db, query, modified);
        if (ok && modified) {
            saveDatabase(db, filename);
        }
        return ok ? 0 : 1;
    }

    runMenu();
    return 0;
}
