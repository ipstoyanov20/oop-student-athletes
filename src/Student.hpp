#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>

class Student {
private:
    std::string facultyNumber;
    std::string name;
    double averageGrade;

public:
    static constexpr double MIN_GRADE = 2.0;
    static constexpr double MAX_GRADE = 6.0;

    Student();
    Student(const std::string& facultyNumber,
            const std::string& name,
            double averageGrade);
    Student(const Student& other);
    Student& operator=(const Student& other) = default;
    virtual ~Student();

    const std::string& getFacultyNumber() const;
    const std::string& getName() const;
    double getAverageGrade() const;

    void setFacultyNumber(const std::string& facultyNumber);
    void setName(const std::string& name);
    void setAverageGrade(double averageGrade);

    virtual void print() const;
};

#endif
