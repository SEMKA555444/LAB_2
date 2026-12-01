#include "matcher.hpp"
#include "data_structures/Array.hpp"

using namespace std;

bool isMatch(const string& s, const string& p) {
    int n = s.size();
    int m = p.size();

    Array<char> textArr;
    create(&textArr, n > 0 ? n : 1);
    for (char c : s) {
        push_back(&textArr, c);
    }

    Array<char> patArr;
    create(&patArr, m > 0 ? m : 1);
    for (char c : p) {
        push_back(&patArr, c);
    }

    int cols = m + 1;
    int totalCells = (n + 1) * cols;
    Array<bool> dp;
    create(&dp, totalCells);
    for (int i = 0; i < totalCells; ++i) {
        push_back(&dp, false);
    }

    change(&dp, 0, true);

    for (int j = 1; j <= m; ++j) {
        if (patArr.data[j - 1] == '*') {
            change(&dp, j, dp.data[j - 1]);
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            char pChar = patArr.data[j - 1];
            char sChar = textArr.data[i - 1];

            if (pChar == '?' || pChar == sChar) {
                change(&dp, i * cols + j, dp.data[(i - 1) * cols + (j - 1)]);
            } else if (pChar == '*') {
                bool ok = dp.data[i * cols + (j - 1)] || dp.data[(i - 1) * cols + j];
                change(&dp, i * cols + j, ok);
            } else {
                change(&dp, i * cols + j, false);
            }
        }
    }

    bool matched = dp.data[n * cols + m];

    destroy(&textArr);
    destroy(&patArr);
    destroy(&dp);

    return matched;
}
