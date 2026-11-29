/*
 * Курсов проект по ООП - система за съхраняване и обработка
 * на информация за студенти-спортисти в университет.
 *
 * Функцията main() изпълнява точки а), б), в) и г) от заданието:
 *   а) въвежда данни за N студенти-спортисти (N <= 50) в масив;
 *   б) отпечатва информацията за всички студенти-спортисти;
 *   в) отпечатва студентите, които тренират даден спорт, и точките им;
 *   г) отпечатва името на студента с най-висок успех в даден спорт.
 */
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include "Player.h"

namespace {

const int MAX_STUDENTS = 50;  // максимален брой студенти (N <= 50)
const int MAX_POINTS = 1000000; // горна граница за броя точки

// ---------------------------------------------------------------------
// Помощни функции за работа с текст
// ---------------------------------------------------------------------

// Премахва интервалите в началото и в края на низ.
std::string trim(const std::string& text) {
    const char* spaces = " \t\r\n";
    std::size_t first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

// Връща копие на низа с малки букви. Работи за латиница и за
// българската кирилица (UTF-8), за да не зависи търсенето по спорт
// от това дали е въведено "Футбол", "футбол" или "ФУТБОЛ".
std::string toLowerCase(const std::string& text) {
    std::string result;
    result.reserve(text.size());

    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(text[i]);

        if (c < 0x80) { // латиница (ASCII)
            result += static_cast<char>(std::tolower(c));
        } else if (c == 0xD0 && i + 1 < text.size()) { // главни букви А-Я
            unsigned char next = static_cast<unsigned char>(text[i + 1]);
            if (next >= 0x90 && next <= 0x9F) {        // А-П -> а-п
                result += static_cast<char>(0xD0);
                result += static_cast<char>(next + 0x20);
            } else if (next >= 0xA0 && next <= 0xAF) { // Р-Я -> р-я
                result += static_cast<char>(0xD1);
                result += static_cast<char>(next - 0x20);
            } else {
                result += static_cast<char>(c);
                result += static_cast<char>(next);
            }
            ++i;
        } else {
            result += static_cast<char>(c);
        }
    }
    return result;
}

// Проверява дали два спорта съвпадат (без значение от главни/малки букви).
bool isSameSport(const std::string& first, const std::string& second) {
    return toLowerCase(trim(first)) == toLowerCase(trim(second));
}

// ---------------------------------------------------------------------
// Помощни функции за въвеждане от клавиатурата
// ---------------------------------------------------------------------

// Извежда подканващ текст и прочита цял ред от клавиатурата.
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nВходът приключи неочаквано. Програмата спира.\n";
        std::exit(EXIT_FAILURE);
    }
    return trim(line);
}

// Чете непразен текст - повтаря въпроса, докато не се въведе стойност.
std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (!value.empty()) {
            return value;
        }
        std::cout << "  Грешка: стойността не може да е празна.\n";
    }
}

// Чете цяло число в интервала [minValue; maxValue].
int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            int value = std::stoi(text, &used);
            if (used == text.size() && value >= minValue && value <= maxValue) {
                return value;
            }
        } catch (const std::exception&) {
            // текстът не е число - съобщението се извежда по-долу
        }
        std::cout << "  Грешка: въведете цяло число от " << minValue
                  << " до " << maxValue << ".\n";
    }
}

// Чете реално число в интервала [minValue; maxValue].
// Приема и десетична запетая (напр. 5,50), и десетична точка (5.50).
double readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        std::string text = readLine(prompt);
        for (char& c : text) {
            if (c == ',') {
                c = '.';
            }
        }
        try {
            std::size_t used = 0;
            double value = std::stod(text, &used);
            if (used == text.size() && value >= minValue && value <= maxValue) {
                return value;
            }
        } catch (const std::exception&) {
            // текстът не е число - съобщението се извежда по-долу
        }
        std::cout << "  Грешка: въведете число от " << std::fixed
                  << std::setprecision(2) << minValue << " до " << maxValue << ".\n";
    }
}

// Проверява дали факултетният номер вече е въведен (сред първите count).
bool facultyNumberExists(const Player players[], int count,
                         const std::string& facultyNumber) {
    for (int i = 0; i < count; ++i) {
        if (players[i].getFacultyNumber() == facultyNumber) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------
// Точки а) - г) от заданието
// ---------------------------------------------------------------------

// а) Въвежда данните за count студенти-спортисти и ги записва в масива.
void inputPlayers(Player players[], int count) {
    for (int i = 0; i < count; ++i) {
        std::cout << "\n--- Студент " << (i + 1) << " от " << count << " ---\n";

        std::string facultyNumber = readNonEmpty("Факултетен номер: ");
        while (facultyNumberExists(players, i, facultyNumber)) {
            std::cout << "  Грешка: вече има студент с този факултетен номер.\n";
            facultyNumber = readNonEmpty("Факултетен номер: ");
        }

        std::string name = readNonEmpty("Име: ");
        double grade = readDouble("Среден успех (2.00 - 6.00): ",
                                  Student::MIN_GRADE, Student::MAX_GRADE);
        std::string sport = readNonEmpty("Спорт: ");
        int points = readInt("Спечелени точки: ", 0, MAX_POINTS);

        // Създава се обект от класа Player и се добавя в масива.
        players[i] = Player(facultyNumber, name, grade, sport, points);
    }
}

// б) Отпечатва информацията за всички студенти-спортисти.
void printAllPlayers(const Player players[], int count) {
    std::cout << "\n========== б) Всички студенти-спортисти ==========\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "\nСтудент " << (i + 1) << ":\n";
        players[i].print(); // извиква предефинирания метод на Player
    }
}

// в) Отпечатва данните и точките на студентите, които тренират
//    въведения от клавиатурата спорт.
void printPlayersBySport(const Player players[], int count) {
    std::cout << "\n========== в) Студенти, които тренират даден спорт ==========\n";
    std::string sport = readNonEmpty("Въведете спорт: ");

    int found = 0;
    for (int i = 0; i < count; ++i) {
        if (isSameSport(players[i].getSport(), sport)) {
            ++found;
            std::cout << '\n' << found << ".\n";
            players[i].print();
        }
    }

    if (found == 0) {
        std::cout << "Няма студенти, които тренират „" << sport << "“.\n";
    } else {
        std::cout << "\nОбщо студенти, които тренират „" << sport << "“: "
                  << found << '\n';
    }
}

// г) Отпечатва името на студента с най-висок успех сред тези,
//    които тренират въведения от клавиатурата спорт.
//    Ако няколко студенти имат еднакъв най-висок успех, се извеждат всички.
void printBestStudentInSport(const Player players[], int count) {
    std::cout << "\n========== г) Най-висок успех в даден спорт ==========\n";
    std::string sport = readNonEmpty("Въведете спорт: ");

    // Намиране на най-високия успех сред студентите от този спорт.
    int bestIndex = -1;
    for (int i = 0; i < count; ++i) {
        if (isSameSport(players[i].getSport(), sport) &&
            (bestIndex == -1 ||
             players[i].getAverageGrade() > players[bestIndex].getAverageGrade())) {
            bestIndex = i;
        }
    }

    if (bestIndex == -1) {
        std::cout << "Няма студенти, които тренират „" << sport << "“.\n";
        return;
    }

    // Събиране на имената на всички студенти с този успех.
    double bestGrade = players[bestIndex].getAverageGrade();
    std::string names;
    int bestCount = 0;
    for (int i = 0; i < count; ++i) {
        if (isSameSport(players[i].getSport(), sport) &&
            players[i].getAverageGrade() == bestGrade) {
            if (bestCount > 0) {
                names += ", ";
            }
            names += players[i].getName();
            ++bestCount;
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    if (bestCount == 1) {
        std::cout << "Студентът с най-висок успех (" << bestGrade
                  << "), който тренира „" << sport << "“, е: " << names << '\n';
    } else {
        std::cout << "Студентите с най-висок успех (" << bestGrade
                  << "), които тренират „" << sport << "“, са: " << names << '\n';
    }
}

} // namespace

int main() {
#ifdef _WIN32
    // Позволява правилно извеждане и въвеждане на кирилица в конзолата на Windows.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "=====================================================\n"
              << "  Система за студенти-спортисти (курсов проект ООП)\n"
              << "=====================================================\n";

    Player players[MAX_STUDENTS]; // масив от студенти-спортисти

    // а) Въвеждане на N и на данните за всеки студент
    int count = readInt("\nВъведете броя на студентите N (1 - 50): ", 1, MAX_STUDENTS);
    inputPlayers(players, count);

    // б) Извеждане на всички студенти-спортисти
    printAllPlayers(players, count);

    // в) Студенти, които тренират даден спорт, и техните точки
    printPlayersBySport(players, count);

    // г) Студент с най-висок успех в даден спорт
    printBestStudentInSport(players, count);

    std::cout << "\nКрай на програмата.\n";
    return 0;
}
