#include "set_ops.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

Database3::~Database3() {
    clearAll();
}

void Database3::clearAll() {
    for (auto& pair : sets) {
        destroySet(pair.second);
        delete pair.second;
    }
    sets.clear();
}

HashSet<string>* Database3::getOrCreateSet(const string& name) {
    if (sets.find(name) == sets.end()) {
        HashSet<string>* s = new HashSet<string>;
        initSet(s);
        sets[name] = s;
    }
    return sets[name];
}

HashSet<string>* Database3::getSet(const string& name) const {
    auto it = sets.find(name);
    if (it == sets.end()) return nullptr;
    return it->second;
}

void Database3::assignSet(const string& name, HashSet<string>* s) {
    if (sets.find(name) != sets.end()) {
        destroySet(sets[name]);
        delete sets[name];
    }
    sets[name] = s;
}

HashSet<string>* setUnion(const HashSet<string>* a, const HashSet<string>* b) {
    int cap = (a ? a->count : 0) + (b ? b->count : 0);
    HashSet<string>* res = new HashSet<string>;
    initSet(res, max(cap, 16));
    if (a) {
        for (const string& x : setElements(a)) {
            setAdd(res, x);
        }
    }
    if (b) {
        for (const string& y : setElements(b)) {
            setAdd(res, y);
        }
    }
    return res;
}

HashSet<string>* setIntersection(const HashSet<string>* a, const HashSet<string>* b) {
    HashSet<string>* res = new HashSet<string>;
    if (!a || !b) {
        initSet(res, 16);
        return res;
    }
    initSet(res, max(min(a->count, b->count), 16));
    const HashSet<string>* smaller = (a->count <= b->count) ? a : b;
    const HashSet<string>* larger = (a->count <= b->count) ? b : a;
    for (const string& x : setElements(smaller)) {
        if (setAt(larger, x)) {
            setAdd(res, x);
        }
    }
    return res;
}

HashSet<string>* setDifference(const HashSet<string>* a, const HashSet<string>* b) {
    HashSet<string>* res = new HashSet<string>;
    if (!a) {
        initSet(res, 16);
        return res;
    }
    initSet(res, max(a->count, 16));
    for (const string& x : setElements(a)) {
        if (!b || !setAt(b, x)) {
            setAdd(res, x);
        }
    }
    return res;
}

vector<string> tokenize(const string& str) {
    vector<string> tokens;
    string current;
    bool inQuotes = false;
    char quoteChar = '\0';

    for (size_t i = 0; i < str.size(); ++i) {
        char c = str[i];
        if (inQuotes) {
            if (c == '\\' && i + 1 < str.size()) {
                current += str[++i];
            } else if (c == quoteChar) {
                inQuotes = false;
            } else {
                current += c;
            }
        } else {
            if (isspace(static_cast<unsigned char>(c))) {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
            } else if (c == '"' || c == '\'') {
                inQuotes = true;
                quoteChar = c;
            } else {
                current += c;
            }
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

string toUpper(const string& s) {
    string res = s;
    for (char& c : res) c = toupper(static_cast<unsigned char>(c));
    return res;
}

bool loadDatabase(Database3& db, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) return false;

    db.clearAll();
    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        vector<string> tokens = tokenize(line);
        if (tokens.size() < 2) continue;
        if (toUpper(tokens[0]) == "SET") {
            HashSet<string>* s = db.getOrCreateSet(tokens[1]);
            for (size_t i = 2; i < tokens.size(); ++i) {
                setAdd(s, tokens[i]);
            }
        }
    }
    return true;
}

bool saveDatabase(const Database3& db, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& pair : db.sets) {
        out << "SET " << pair.first;
        for (const string& el : setElements(pair.second)) {
            out << " " << el;
        }
        out << "\n";
    }
    return true;
}

bool executeQuery(Database3& db, const string& queryStr, bool& modified) {
    modified = false;
    vector<string> tokens = tokenize(queryStr);
    if (tokens.empty()) return true;

    string cmd = toUpper(tokens[0]);

    if (cmd == "SETADD") {
        if (tokens.size() < 3) {
            cerr << "Использование: SETADD <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getOrCreateSet(tokens[1]);
        if (setAdd(s, tokens[2])) {
            modified = true;
            cout << "OK (" << tokens[2] << " добавлен в " << tokens[1] << ")" << endl;
        } else {
            cout << "EXISTS" << endl;
        }
        return true;
    }

    if (cmd == "SETDEL") {
        if (tokens.size() < 3) {
            cerr << "Использование: SETDEL <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        if (!s) {
            cout << "NOT_FOUND" << endl;
            return true;
        }
        if (setDel(s, tokens[2])) {
            modified = true;
            cout << "OK (" << tokens[2] << " удален из " << tokens[1] << ")" << endl;
        } else {
            cout << "NOT_FOUND" << endl;
        }
        return true;
    }

    if (cmd == "SET_AT") {
        if (tokens.size() < 3) {
            cerr << "Использование: SET_AT <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        cout << (s && setAt(s, tokens[2]) ? "true" : "false") << endl;
        return true;
    }

    if (cmd == "SETUNION" || cmd == "UNION") {
        if (tokens.size() < 4) {
            cerr << "Использование: SETUNION <setA> <setB> <result_set>" << endl;
            return false;
        }
        HashSet<string>* result = setUnion(db.getSet(tokens[1]), db.getSet(tokens[2]));
        cout << tokens[3] << " = A U B = ";
        setPrint(result);
        db.assignSet(tokens[3], result);
        modified = true;
        return true;
    }

    if (cmd == "SETINTERSECT" || cmd == "INTERSECT") {
        if (tokens.size() < 4) {
            cerr << "Использование: SETINTERSECT <setA> <setB> <result_set>" << endl;
            return false;
        }
        HashSet<string>* result = setIntersection(db.getSet(tokens[1]), db.getSet(tokens[2]));
        cout << tokens[3] << " = A ^ B = ";
        setPrint(result);
        db.assignSet(tokens[3], result);
        modified = true;
        return true;
    }

    if (cmd == "SETDIFF" || cmd == "DIFF") {
        if (tokens.size() < 4) {
            cerr << "Использование: SETDIFF <setA> <setB> <result_set>" << endl;
            return false;
        }
        HashSet<string>* result = setDifference(db.getSet(tokens[1]), db.getSet(tokens[2]));
        cout << tokens[3] << " = A \\ B = ";
        setPrint(result);
        db.assignSet(tokens[3], result);
        modified = true;
        return true;
    }

    if (cmd == "SETPRINT" || cmd == "PRINT") {
        if (tokens.size() < 2) {
            cerr << "Использование: PRINT <set_name>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        if (!s) {
            cout << tokens[1] << " = { }" << endl;
        } else {
            cout << tokens[1] << " = ";
            setPrint(s);
        }
        return true;
    }

    cerr << "Неизвестная команда: " << cmd << endl;
    return false;
}
