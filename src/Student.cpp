#include "Student.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

// Конструктор по подразбиране - създава студент без данни
// и с минималния възможен успех.
Student::Student()
    : facultyNumber(""), name(""), averageGrade(MIN_GRADE) {}

// Конструктор с параметри. Успехът се задава чрез setAverageGrade(),
// за да се провери дали е в допустимия интервал.
Student::Student(const std::string& facultyNumber,
                 const std::string& name,
                 double averageGrade)
    : facultyNumber(facultyNumber), name(name), averageGrade(MIN_GRADE) {
    setAverageGrade(averageGrade);
}

// Копиращ конструктор - създава копие на друг студент.
Student::Student(const Student& other)
    : facultyNumber(other.facultyNumber),
      name(other.name),
      averageGrade(other.averageGrade) {}

// Деструктор. Класът не заделя динамична памет, затова тялото е празно.
// Деструкторът е виртуален, за да се унищожават правилно и обектите
// от наследника Player.
Student::~Student() {}

// --- Методи за четене ---

const std::string& Student::getFacultyNumber() const {
    return facultyNumber;
}

const std::string& Student::getName() const {
    return name;
}

double Student::getAverageGrade() const {
    return averageGrade;
}

// --- Методи за промяна ---

void Student::setFacultyNumber(const std::string& facultyNumber) {
    this->facultyNumber = facultyNumber;
}

void Student::setName(const std::string& name) {
    this->name = name;
}

// Задава средния успех. При стойност извън интервала [2.00; 6.00]
// се хвърля изключение и успехът не се променя.
void Student::setAverageGrade(double averageGrade) {
    if (averageGrade < MIN_GRADE || averageGrade > MAX_GRADE) {
        throw std::invalid_argument("Средният успех трябва да е между 2.00 и 6.00.");
    }
    this->averageGrade = averageGrade;
}

// Отпечатва факултетния номер, името и средния успех.
void Student::print() const {
    std::cout << "  Факултетен номер: " << facultyNumber << '\n'
              << "  Име:              " << name << '\n'
              << "  Среден успех:     " << std::fixed << std::setprecision(2)
              << averageGrade << '\n';
}
