#pragma once
#include <iostream>
#include <string>
#include <array>
#include <numeric>
#include <limits>

// Класс «студент»: ФИО, группа, номер зачётной книжки, 4 оценки за сессию.
class Student {
public:
    // Конструктор по умолчанию (нужен для создания пустого объекта перед чтением из файла)
    Student() : marks_{ 0, 0, 0, 0 } {}

    // Конструктор с параметрами
    Student(std::string fio, std::string group, std::string recordBook, std::array<int, 4> marks)
        : fio_(std::move(fio)), group_(std::move(group)),
          recordBook_(std::move(recordBook)), marks_(marks) {}

    // Конструкторы копирования/перемещения и операции присваивания.
    // Свои реализации НЕ нужны: поля (string, array<int,4>) сами корректно копируются
    // и перемещаются, ресурсами через сырые указатели класс не владеет (правило нуля).
    // Явное "= default" показывает, что они есть и используются в программе.
    Student(const Student&) = default;
    Student(Student&&) noexcept = default;
    Student& operator=(const Student&) = default;
    Student& operator=(Student&&) noexcept = default;
    ~Student() = default;

    const std::string& fio() const { return fio_; }
    const std::string& group() const { return group_; }
    const std::string& recordBook() const { return recordBook_; }
    const std::array<int, 4>& marks() const { return marks_; }

    // Порядок по ФИО: по нему упорядочен std::set
    bool operator<(const Student& other) const { return fio_ < other.fio_; }

    // Равенство по ФИО: нужно для std::unordered_set (согласовано с operator<:
    // два студента с одинаковым ФИО считаются одним и тем же элементом в обоих контейнерах)
    bool operator==(const Student& other) const { return fio_ == other.fio_; }

    // Чтение объекта из потока (формат описан в input.txt)
    friend std::istream& operator>>(std::istream& in, Student& s) {
        std::getline(in >> std::ws, s.fio_);
        std::getline(in, s.group_);
        std::getline(in, s.recordBook_);
        for (int& m : s.marks_) in >> m;
        return in;
    }

    // Перегруженная операция вставки в поток
    friend std::ostream& operator<<(std::ostream& out, const Student& s) {
        out << s.fio_ << ", group " << s.group_ << ", record book " << s.recordBook_
            << ", marks:";
        for (int m : s.marks_) out << ' ' << m;
        return out;
    }

private:
    std::string fio_;
    std::string group_;
    std::string recordBook_;
    std::array<int, 4> marks_;
};

// Хеш-функция для unordered_set: хеш от ФИО (согласован с operator==)
namespace std {
    template <>
    struct hash<Student> {
        size_t operator()(const Student& s) const noexcept {
            return hash<string>()(s.fio());
        }
    };
}
