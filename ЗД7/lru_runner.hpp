#pragma once

#include <string>
#include <vector>

using namespace std;

vector<int> processQueries(int capacity, const vector<string>& tokens, bool verbose = false);
vector<string> splitWords(const string& str);
void printOutput(const vector<int>& results);
