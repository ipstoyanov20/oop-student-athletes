#ifndef STUDENT_H
#define STUDENT_H

#include <string>

/*
 * Клас Student - описва студент в университета.
 *
 * Пази факултетен номер, име и среден успех. Полетата са с private
 * достъп и се четат/променят само чрез методите за достъп (get/set).
 * Класът е базов за класа Player (Спортист).
 */
class Student {
private:
    std::string facultyNumber; // факултетен номер
    std::string name;          // име на студента
    double averageGrade;       // среден успех (от 2.00 до 6.00)

public:
    static constexpr double MIN_GRADE = 2.0; // най-нисък възможен успех
    static constexpr double MAX_GRADE = 6.0; // най-висок възможен успех

    // --- Конструктори и деструктор ---
    Student();                                          // по подразбиране
    Student(const std::string& facultyNumber,
            const std::string& name,
            double averageGrade);                       // с параметри
    Student(const Student& other);                      // копиращ
    Student& operator=(const Student& other) = default; // присвояване
    virtual ~Student();                                 // деструктор

    // --- Методи за достъп: четене (get) ---
    const std::string& getFacultyNumber() const;
    const std::string& getName() const;
    double getAverageGrade() const;

    // --- Методи за достъп: промяна (set) ---
    void setFacultyNumber(const std::string& facultyNumber);
    void setName(const std::string& name);
    void setAverageGrade(double averageGrade);

    // Отпечатва информацията за студента на екрана.
    // Виртуален е, за да може наследникът Player да го предефинира.
    virtual void print() const;
};

#endif // STUDENT_H
