#pragma once

#include <map>
#include <string>
#include <vector>
#include "data_structures/HashSet.hpp"

using namespace std;

struct Database3 {
    map<string, HashSet<string>*> sets;

    ~Database3();
    void clearAll();
    HashSet<string>* getOrCreateSet(const string& name);
    HashSet<string>* getSet(const string& name) const;
    void assignSet(const string& name, HashSet<string>* s);
};

HashSet<string>* setUnion(const HashSet<string>* a, const HashSet<string>* b);
HashSet<string>* setIntersection(const HashSet<string>* a, const HashSet<string>* b);
HashSet<string>* setDifference(const HashSet<string>* a, const HashSet<string>* b);

vector<string> tokenize(const string& str);
string toUpper(const string& s);
bool loadDatabase(Database3& db, const string& filename);
bool saveDatabase(const Database3& db, const string& filename);
bool executeQuery(Database3& db, const string& queryStr, bool& modified);
