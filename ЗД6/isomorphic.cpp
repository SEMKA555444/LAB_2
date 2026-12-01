#include "isomorphic.hpp"
#include "data_structures/HashTable.hpp"

using namespace std;

bool areIsomorphic(const string& a, const string& b) {
    if (a.length() != b.length()) return false;

    HashTable<char, char> mapAB;
    HashTable<char, char> mapBA;
    initTable(&mapAB, 127, true);
    initTable(&mapBA, 127, true);

    bool ok = true;
    for (size_t i = 0; i < a.length(); ++i) {
        char ca = a[i];
        char cb = b[i];

        char mappedB = 0;
        if (findTable(&mapAB, ca, mappedB)) {
            if (mappedB != cb) {
                ok = false;
                break;
            }
        } else {
            insertTable(&mapAB, ca, cb);
        }

        char mappedA = 0;
        if (findTable(&mapBA, cb, mappedA)) {
            if (mappedA != ca) {
                ok = false;
                break;
            }
        } else {
            insertTable(&mapBA, cb, ca);
        }
    }

    destroyTable(&mapAB);
    destroyTable(&mapBA);
    return ok;
}
