#ifndef PLAYER_H
#define PLAYER_H

#include <string>

#include "Student.h"

/*
 * Клас Player (Спортист) - наследник на класа Student.
 *
 * Освен данните на студента пази име на спорт и брой спечелени точки.
 * Полетата са с private достъп. Методът print() е предефиниран, така че
 * да отпечатва пълната информация за играча.
 */
class Player : public Student {
private:
    std::string sport; // име на спорта, който студентът тренира
    int points;        // брой спечелени точки

public:
    // --- Конструктори и деструктор ---
    Player();                                         // по подразбиране
    Player(const std::string& facultyNumber,
           const std::string& name,
           double averageGrade,
           const std::string& sport,
           int points);                               // с параметри
    Player(const Player& other);                      // копиращ
    Player& operator=(const Player& other) = default; // присвояване
    ~Player() override;                               // деструктор

    // --- Методи за достъп: четене (get) ---
    const std::string& getSport() const;
    int getPoints() const;

    // --- Методи за достъп: промяна (set) ---
    void setSport(const std::string& sport);
    void setPoints(int points);

    // Предефиниран метод - отпечатва пълната информация за играча:
    // данните на студента + спорт и спечелени точки.
    void print() const override;
};

#endif // PLAYER_H
