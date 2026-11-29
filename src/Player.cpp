#include "Player.h"

#include <iostream>
#include <stdexcept>

// Конструктор по подразбиране - извиква конструктора по подразбиране
// на базовия клас Student и нулира данните за спорта.
Player::Player()
    : Student(), sport(""), points(0) {}

// Конструктор с параметри - данните на студента се предават
// на конструктора на базовия клас, а точките се проверяват чрез setPoints().
Player::Player(const std::string& facultyNumber,
               const std::string& name,
               double averageGrade,
               const std::string& sport,
               int points)
    : Student(facultyNumber, name, averageGrade), sport(sport), points(0) {
    setPoints(points);
}

// Копиращ конструктор - копира и частта Student, и данните за спорта.
Player::Player(const Player& other)
    : Student(other), sport(other.sport), points(other.points) {}

// Деструктор. Няма динамично заделени ресурси, затова тялото е празно.
// След него автоматично се извиква деструкторът на Student.
Player::~Player() {}

// --- Методи за четене ---

const std::string& Player::getSport() const {
    return sport;
}

int Player::getPoints() const {
    return points;
}

// --- Методи за промяна ---

void Player::setSport(const std::string& sport) {
    this->sport = sport;
}

// Задава броя спечелени точки. Отрицателен брой не е позволен.
void Player::setPoints(int points) {
    if (points < 0) {
        throw std::invalid_argument("Броят точки не може да е отрицателен.");
    }
    this->points = points;
}

// Предефиниран метод: първо отпечатва данните на студента
// (чрез метода на базовия клас), след това спорта и точките.
void Player::print() const {
    Student::print();
    std::cout << "  Спорт:            " << sport << '\n'
              << "  Спечелени точки:  " << points << '\n';
}
