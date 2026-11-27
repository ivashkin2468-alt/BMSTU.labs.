// Лабораторная работа № 4. Вариант 10.
// Объект - студент, сортировка по ФИО.
// Исходный контейнер list, копируем в vector.
#include <iostream>
#include <fstream>
#include <list>
#include <vector>
#include <algorithm>
#include <utility>
#include "Student.h"
using namespace std;

template <class Container>
void printContainer(ostream& out, const string& title, const Container& c) {
    out << title << endl;
    for (const auto& s : c) out << s << endl;   // используется перегруженная <<
    out << endl;
}

int main() {
    ifstream fin("input.txt");
    if (!fin) { cerr << "Error: input.txt not found\n"; return 1; }
    ofstream fout("output.txt");
    if (!fout) { cerr << "Error: cannot create output.txt\n"; return 2; }

    // Чтение исходных данных: сначала n, затем n студентов
    int n = 0;
    fin >> n;
    list<Student> students;
    for (int i = 0; i < n; i++) {
        Student s;
        if (!(fin >> s)) break;
        students.push_back(std::move(s));     // перемещение объекта в контейнер
    }

    // Демонстрация конструкторов и присваиваний
    if (!students.empty()) {
        Student a(students.front());          // конструктор копирования
        Student b(std::move(a));              // конструктор перемещения
        Student c;                            // конструктор по умолчанию
        c = b;                                // присваивание с копированием
        Student d;
        d = std::move(c);                     // присваивание с перемещением
        Student e("Test Test Test", "IU8-00", "00У000", { 5, 5, 5, 5 }); // конструктор с параметрами
        fout << "Demo of constructors:" << endl << d << endl << e << endl << endl;
    }

    printContainer(fout, "Source list:", students);

    // Копирование list -> vector алгоритмом std::copy (до сортировки).
    // У vector должен быть заранее задан размер, иначе std::copy запишет в чужую память.
    vector<Student> copied(students.size());
    copy(students.begin(), students.end(), copied.begin());

    // Сортировка исходного list методом list::sort() без параметров (использует operator<)
    students.sort();

    printContainer(fout, "Source list after sort by name:", students);
    printContainer(fout, "Vector (copy of the source list before sort):", copied);
    return 0;
}
