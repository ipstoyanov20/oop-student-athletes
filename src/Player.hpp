#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>

#include "Student.hpp"

class Player : public Student {
private:
    std::string sport;
    int points;

public:
    Player();
    Player(const std::string& facultyNumber,
           const std::string& name,
           double averageGrade,
           const std::string& sport,
           int points);
    Player(const Player& other);
    Player& operator=(const Player& other) = default;
    ~Player() override;

    const std::string& getSport() const;
    int getPoints() const;

    void setSport(const std::string& sport);
    void setPoints(int points);

    void print() const override;
};

#endif
