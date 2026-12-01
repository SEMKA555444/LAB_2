#include "bst.hpp"
#include "interactive.hpp"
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
        vector<int> nums;
        for (int i = 1; i < argc; ++i) {
            try {
                int val = stoi(argv[i]);
                nums.push_back(val);
                if (val == 0) break;
            } catch (...) {
            }
        }
        if (!nums.empty()) {
            CompleteBinaryTree tree;
            initTree(&tree);
            vector<int> leaves = processTreeLeaves(nums, &tree);
            printLeavesResult(leaves);
            destroyTree(&tree);
            return 0;
        }
    }

    runMenu();
    return 0;
}
