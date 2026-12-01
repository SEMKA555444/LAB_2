#pragma once

#include <map>
#include <string>
#include <vector>
#include "data_structures/HashSet.hpp"

using namespace std;

struct SetDatabase {
    map<string, HashSet<string>*> sets;

    ~SetDatabase();
    void clearAll();
    HashSet<string>* getOrCreateSet(const string& name);
    HashSet<string>* getSet(const string& name);
};

vector<string> tokenize(const string& str);
string toUpper(const string& s);
bool loadDatabase(SetDatabase& db, const string& filename);
bool saveDatabase(const SetDatabase& db, const string& filename);
bool executeQuery(SetDatabase& db, const string& queryStr, bool& modified);
