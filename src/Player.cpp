#include "Player.hpp"

#include <iostream>
#include <stdexcept>

Player::Player()
    : Student(), sport(""), points(0) {}

Player::Player(const std::string& facultyNumber,
               const std::string& name,
               double averageGrade,
               const std::string& sport,
               int points)
    : Student(facultyNumber, name, averageGrade), sport(sport), points(0) {
    setPoints(points);
}

Player::Player(const Player& other)
    : Student(other), sport(other.sport), points(other.points) {}

Player::~Player() {}

const std::string& Player::getSport() const {
    return sport;
}

int Player::getPoints() const {
    return points;
}

void Player::setSport(const std::string& sport) {
    this->sport = sport;
}

void Player::setPoints(int points) {
    if (points < 0) {
        throw std::invalid_argument("Броят точки не може да е отрицателен.");
    }
    this->points = points;
}

void Player::print() const {
    Student::print();
    std::cout << "  Спорт:            " << sport << '\n'
              << "  Спечелени точки:  " << points << '\n';
}
