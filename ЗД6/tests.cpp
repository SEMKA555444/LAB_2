#include "tests.hpp"
#include "isomorphic.hpp"
#include <iostream>

using namespace std;

void testIsomorphic(const string& a, const string& b) {
    bool res = areIsomorphic(a, b);
    cout << "\"" << a << "\" и \"" << b << "\" "
         << (res ? "изоморфны." : "не изоморфны.") << endl;
}

void runIsomorphicTests() {
    cout << "\n============================================================" << endl;
    cout << " Подзадание 6.2: Изоморфные строки (Вариант 6)" << endl;
    cout << "============================================================" << endl;

    cout << "\n[Примеры из задания в PDF]:" << endl;
    testIsomorphic("fall", "redd");
    testIsomorphic("mad", "odd");
    testIsomorphic("dad", "ada");

    cout << "\n[Дополнительные тесты]:" << endl;
    testIsomorphic("paper", "title");
    testIsomorphic("foo", "bar");
    testIsomorphic("ab", "aa");
    testIsomorphic("abcdef", "uvwxyz");
}
