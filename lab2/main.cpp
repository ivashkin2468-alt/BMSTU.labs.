// Лабораторная работа № 2. Вариант 10.
// Структура «автобус»: модель, длина, высота, максимальное число пассажиров.
// Запуск: lab2 write|read text|binary имя_файла
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

struct BUS {
    string model;   // модель (название)
    double length;  // длина, м
    double height;  // высота, м
    int maxPassengers; // максимальное число пассажиров
};

// ---------- ввод с клавиатуры и печать ----------
void inputBus(BUS& b, int number) {
    cout << "Bus N=" << number << endl;
    cout << "Model: ";
    getline(cin, b.model);
    cout << "Length (m): ";
    cin >> b.length;
    cout << "Height (m): ";
    cin >> b.height;
    cout << "Max passengers: ";
    cin >> b.maxPassengers;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // убираем остаток строки перед следующим getline
}

void printBuses(ostream& out, const vector<BUS>& buses) {
    for (const auto& b : buses)
        out << b.model << ", length " << b.length << " m, height " << b.height
            << " m, passengers " << b.maxPassengers << endl;
}

// ---------- текстовый режим ----------
void writeBusText(ostream& out, const BUS& b) {
    out << b.model << endl;                                           // строка целиком, с пробелами
    out << b.length << ' ' << b.height << ' ' << b.maxPassengers << endl; // числа через пробел
}

void readBusText(istream& in, BUS& b) {
    getline(in, b.model);
    in >> b.length >> b.height >> b.maxPassengers;
    in.ignore(numeric_limits<streamsize>::max(), '\n'); // переходим к началу следующей записи
}

// ---------- двоичный режим ----------
void writeBusBinary(ostream& out, const BUS& b) {
    out << b.model << ends;                                  // строка + нулевой байт как признак конца
    out.write((const char*)&b.length, sizeof(b.length));
    out.write((const char*)&b.height, sizeof(b.height));
    out.write((const char*)&b.maxPassengers, sizeof(b.maxPassengers));
}

void readBusBinary(istream& in, BUS& b) {
    getline(in, b.model, '\0');                              // читаем до нулевого байта
    in.read((char*)&b.length, sizeof(b.length));
    in.read((char*)&b.height, sizeof(b.height));
    in.read((char*)&b.maxPassengers, sizeof(b.maxPassengers));
}

int main(int argc, const char* argv[]) {
    if (argc != 4) {
        cerr << "Error: use three parameters: write|read text|binary file_name\n";
        return 5;
    }
    const string mode(argv[1]);      // write или read
    const string openMode(argv[2]);  // text или binary
    const string fileName(argv[3]);  // имя файла

    if (openMode != "text" && openMode != "binary") {
        cerr << "Error: second parameter must be text or binary\n";
        return 4;
    }
    const bool isBinary = (openMode == "binary");

    vector<BUS> buses;
    int n = 0;

    if (mode == "write") {
        cout << "n="; cin >> n;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        buses.resize(n);
        for (int i = 0; i < n; i++) inputBus(buses[i], i + 1);

        ofstream fout(fileName, isBinary ? ios::binary : ios::out);
        if (!fout) { cerr << "Error, cannot open file for writing\n"; return 1; }

        if (isBinary) fout.write((const char*)&n, sizeof(n));
        else fout << n << endl;
        for (const auto& b : buses) {
            if (isBinary) writeBusBinary(fout, b);
            else writeBusText(fout, b);
        }
        fout.close();
        cout << endl << "Entered data:" << endl;
        printBuses(cout, buses);
    }
    else if (mode == "read") {
        ifstream fin(fileName, isBinary ? ios::binary : ios::in);
        if (!fin) { cerr << "Error, file not found\n"; return 1; }

        if (isBinary) fin.read((char*)&n, sizeof(n));
        else { fin >> n; fin.ignore(numeric_limits<streamsize>::max(), '\n'); }
        buses.resize(n);
        for (auto& b : buses) {
            if (isBinary) readBusBinary(fin, b);
            else readBusText(fin, b);
        }
        fin.close();
        printBuses(cout, buses);
    }
    else {
        cerr << "Error: first parameter must be write or read\n";
        return 3;
    }
    return 0;
}
