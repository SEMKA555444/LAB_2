#include "set_db.hpp"
#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

SetDatabase::~SetDatabase() {
    clearAll();
}

void SetDatabase::clearAll() {
    for (auto& pair : sets) {
        destroySet(pair.second);
        delete pair.second;
    }
    sets.clear();
}

HashSet<string>* SetDatabase::getOrCreateSet(const string& name) {
    if (sets.find(name) == sets.end()) {
        HashSet<string>* s = new HashSet<string>;
        initSet(s);
        sets[name] = s;
    }
    return sets[name];
}

HashSet<string>* SetDatabase::getSet(const string& name) {
    if (sets.find(name) == sets.end()) return nullptr;
    return sets[name];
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

bool loadDatabase(SetDatabase& db, const string& filename) {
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

bool saveDatabase(const SetDatabase& db, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& pair : db.sets) {
        out << "SET " << pair.first;
        vector<string> elems = setElements(pair.second);
        for (const string& el : elems) {
            out << " " << el;
        }
        out << "\n";
    }
    return true;
}

bool executeQuery(SetDatabase& db, const string& queryStr, bool& modified) {
    modified = false;
    vector<string> tokens = tokenize(queryStr);
    if (tokens.empty()) return true;

    string cmd = toUpper(tokens[0]);

    if (cmd == "SETADD") {
        if (tokens.size() < 3) {
            cerr << "Ошибка: использование SETADD <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getOrCreateSet(tokens[1]);
        if (setAdd(s, tokens[2])) {
            modified = true;
            cout << "OK (элемент \"" << tokens[2] << "\" добавлен в множество " << tokens[1] << ")" << endl;
        } else {
            cout << "EXISTS (элемент \"" << tokens[2] << "\" уже присутствует в множестве " << tokens[1] << ")" << endl;
        }
        return true;
    }

    if (cmd == "SETDEL") {
        if (tokens.size() < 3) {
            cerr << "Ошибка: использование SETDEL <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        if (!s) {
            cout << "NOT_FOUND (множество " << tokens[1] << " не существует)" << endl;
            return true;
        }
        if (setDel(s, tokens[2])) {
            modified = true;
            cout << "OK (элемент \"" << tokens[2] << "\" удален из множества " << tokens[1] << ")" << endl;
        } else {
            cout << "NOT_FOUND (элемент \"" << tokens[2] << "\" отсутствует в множестве " << tokens[1] << ")" << endl;
        }
        return true;
    }

    if (cmd == "SET_AT") {
        if (tokens.size() < 3) {
            cerr << "Ошибка: использование SET_AT <set_name> <value>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        cout << (s && setAt(s, tokens[2]) ? "true" : "false") << endl;
        return true;
    }

    if (cmd == "SETPRINT" || cmd == "PRINT") {
        if (tokens.size() < 2) {
            cerr << "Ошибка: использование PRINT <set_name>" << endl;
            return false;
        }
        HashSet<string>* s = db.getSet(tokens[1]);
        if (!s) {
            cout << "Множество " << tokens[1] << " пусто или не существует." << endl;
        } else {
            cout << tokens[1] << " = ";
            setPrint(s);
        }
        return true;
    }

    cerr << "Неизвестная команда: " << cmd << endl;
    return false;
}
