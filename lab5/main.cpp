// Лабораторная работа № 5. Вариант 10.
// Класс Student из ЛР4: добавление в set (порядок по ФИО) и в unordered_set.
#include <iostream>
#include <fstream>
#include <set>
#include <unordered_set>
#include "Student.h"
using namespace std;

template <class Container>
void printContainer(ostream& out, const string& title, const Container& c) {
    out << title << endl;
    for (const auto& s : c) out << s << endl;
    out << endl;
}

int main() {
    ifstream fin("input.txt");
    if (!fin) { cerr << "Error: input.txt not found\n"; return 1; }
    ofstream fout("output.txt");
    if (!fout) { cerr << "Error: cannot create output.txt\n"; return 2; }

    int n = 0;
    fin >> n;

    set<Student> orderedSet;            // упорядочен по ФИО (operator<)
    unordered_set<Student> hashSet;     // порядок не определён (hash + operator==)

    for (int i = 0; i < n; i++) {
        Student s;
        if (!(fin >> s)) break;
        orderedSet.insert(s);
        hashSet.insert(std::move(s));
    }

    printContainer(fout, "set (sorted by name):", orderedSet);
    printContainer(fout, "unordered_set (order is not defined):", hashSet);

    // Повторная вставка: дубликат по ФИО не добавляется
    if (!orderedSet.empty()) {
        Student dup = *orderedSet.begin();
        bool addedToSet = orderedSet.insert(dup).second;
        bool addedToHash = hashSet.insert(dup).second;
        fout << "Insert duplicate: set=" << boolalpha << addedToSet
             << ", unordered_set=" << addedToHash << endl;
        fout << "Sizes: set=" << orderedSet.size() << ", unordered_set=" << hashSet.size() << endl;
    }
    return 0;
}
