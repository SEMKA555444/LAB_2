#include "lru_runner.hpp"
#include "data_structures/LRUCache.hpp"
#include <iostream>
#include <sstream>

using namespace std;

vector<int> processQueries(int capacity, const vector<string>& tokens, bool verbose) {
    LRUCache cache;
    initLRU(&cache, capacity);
    vector<int> getResults;

    size_t i = 0;
    while (i < tokens.size()) {
        string cmd = tokens[i++];
        if (cmd == "SET" && i + 1 < tokens.size()) {
            int key = stoi(tokens[i++]);
            int val = stoi(tokens[i++]);
            lruSet(&cache, key, val);
            if (verbose) {
                cout << "  SET " << key << " " << val << "  -->  ";
                printLRUState(&cache);
            }
        } else if (cmd == "GET" && i < tokens.size()) {
            int key = stoi(tokens[i++]);
            int val = lruGet(&cache, key);
            getResults.push_back(val);
            if (verbose) {
                cout << "  GET " << key << " = " << val << "  -->  ";
                printLRUState(&cache);
            }
        }
    }

    destroyLRU(&cache);
    return getResults;
}

vector<string> splitWords(const string& str) {
    vector<string> words;
    stringstream ss(str);
    string w;
    while (ss >> w) words.push_back(w);
    return words;
}

void printOutput(const vector<int>& results) {
    cout << "Вывод:";
    for (int res : results) {
        cout << " " << res;
    }
    cout << endl;
}
