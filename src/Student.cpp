#include "Student.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

Student::Student()
    : facultyNumber(""), name(""), averageGrade(MIN_GRADE) {}

Student::Student(const std::string& facultyNumber,
                 const std::string& name,
                 double averageGrade)
    : facultyNumber(facultyNumber), name(name), averageGrade(MIN_GRADE) {
    setAverageGrade(averageGrade);
}

Student::Student(const Student& other)
    : facultyNumber(other.facultyNumber),
      name(other.name),
      averageGrade(other.averageGrade) {}

Student::~Student() {}

const std::string& Student::getFacultyNumber() const {
    return facultyNumber;
}

const std::string& Student::getName() const {
    return name;
}

double Student::getAverageGrade() const {
    return averageGrade;
}

void Student::setFacultyNumber(const std::string& facultyNumber) {
    this->facultyNumber = facultyNumber;
}

void Student::setName(const std::string& name) {
    this->name = name;
}

void Student::setAverageGrade(double averageGrade) {
    if (averageGrade < MIN_GRADE || averageGrade > MAX_GRADE) {
        throw std::invalid_argument("Средният успех трябва да е между 2.00 и 6.00.");
    }
    this->averageGrade = averageGrade;
}

void Student::print() const {
    std::cout << "  Факултетен номер: " << facultyNumber << '\n'
              << "  Име:              " << name << '\n'
              << "  Среден успех:     " << std::fixed << std::setprecision(2)
              << averageGrade << '\n';
}
