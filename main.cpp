#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

using namespace std;

enum class Specialty {
    ComputerScience,
    Informatics,
    MathEconomics,
    PhysicsInformatics,
    LaborTraining
};

const char* specialtyName(Specialty s) {
    switch (s) {
        case Specialty::ComputerScience:
            return "Комп'ютерні науки";
        case Specialty::Informatics:
            return "Інформатика";
        case Specialty::MathEconomics:
            return "Математика та економіка";
        case Specialty::PhysicsInformatics:
            return "Фізика та інформатика";
        case Specialty::LaborTraining:
            return "Трудове навчання";
    }
    return "Невідомо";
}

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;

    ThirdGrade() : programming(0) {}
};

struct Student {
    string surname;
    int course{};
    Specialty specialty{};
    int physics{};
    int mathematics{};
    ThirdGrade third{};
};

int thirdGrade(const Student& s) {
    switch (s.specialty) {
        case Specialty::ComputerScience:
            return s.third.programming;
        case Specialty::Informatics:
            return s.third.numericalMethods;
        default:
            return s.third.pedagogy;
    }
}

void setThirdGrade(Student& s, int grade) {
    switch (s.specialty) {
        case Specialty::ComputerScience:
            s.third.programming = grade;
            break;
        case Specialty::Informatics:
            s.third.numericalMethods = grade;
            break;
        default:
            s.third.pedagogy = grade;
            break;
    }
}

vector<Student> createStudents() {
    int n;

    cout << "Кількість студентів: ";

    while (!(cin >> n) || n <= 0) {
        cout << "Введіть додатне ціле число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    }

    vector<Student> students(static_cast<size_t>(n));

    cout << "Спеціальності:\\n"
         << "1 — Комп'ютерні науки\\n"
         << "2 — Інформатика\\n"
         << "3 — Математика та економіка\\n"
         << "4 — Фізика та інформатика\\n"
         << "5 — Трудове навчання\\n";

    for (int i = 0; i < n; ++i) {
        int spec;

        cout << "\\nСтудент " << i + 1
             << " (прізвище курс спеціальність[1-5] "
             << "фізика математика третя_оцінка):\\n";

        cin >> students[i].surname
            >> students[i].course
            >> spec
            >> students[i].physics
            >> students[i].mathematics;

        while (spec < 1 || spec > 5) {
            cout << "Номер спеціальності має бути від 1 до 5. "
                 << "Повторіть введення: ";
            cin >> spec;
        }

        students[i].specialty =
            static_cast<Specialty>(spec - 1);

        int grade;
        cin >> grade;

        setThirdGrade(students[i], grade);
    }

    return students;
}

void printStudents(const vector<Student>& students) {
    cout << "\\nСПИСОК СТУДЕНТІВ\\n";

    cout << left
         << setw(4) << "№"
         << setw(18) << "Прізвище"
         << setw(7) << "Курс"
         << setw(27) << "Спеціальність"
         << right
         << setw(9) << "Фізика"
         << setw(12) << "Матем."
         << setw(12) << "Програм."
         << setw(12) << "Числ.мет."
         << setw(12) << "Педагог."
         << '\\n';

    for (size_t i = 0; i < students.size(); ++i) {
        const auto& s = students[i];

        cout << left
             << setw(4) << i + 1
             << setw(18) << s.surname
             << setw(7) << s.course
             << setw(27) << specialtyName(s.specialty)
             << right
             << setw(9) << s.physics
             << setw(12) << s.mathematics;

        cout << setw(12)
             << (s.specialty == Specialty::ComputerScience
                 ? thirdGrade(s) : 0)

             << setw(12)
             << (s.specialty == Specialty::Informatics
                 ? thirdGrade(s) : 0)

             << setw(12)
             << (s.specialty != Specialty::ComputerScience &&
                 s.specialty != Specialty::Informatics
                 ? thirdGrade(s) : 0)

             << '\\n';
    }
}

double averageGrade(const Student& s) {
    return (s.physics + s.mathematics + thirdGrade(s)) / 3.0;
}

double minimumAverage(const vector<Student>& students) {
    double result = averageGrade(students.front());

    for (const auto& s : students) {
        if (averageGrade(s) < result) {
            result = averageGrade(s);
        }
    }

    return result;
}

struct GradeCounts {
    int physics{};
    int mathematics{};
    int programming{};
    int numericalMethods{};
    int pedagogy{};
};

GradeCounts countGoodGrades(const vector<Student>& students) {
    GradeCounts c;

    for (const auto& s : students) {
        if (s.physics == 4)
            ++c.physics;

        if (s.mathematics == 4)
            ++c.mathematics;

        if (s.specialty == Specialty::ComputerScience &&
            thirdGrade(s) == 4) {
            ++c.programming;
        }
        else if (s.specialty == Specialty::Informatics &&
                 thirdGrade(s) == 4) {
            ++c.numericalMethods;
        }
        else if (thirdGrade(s) == 4) {
            ++c.pedagogy;
        }
    }

    return c;
}

void printResults(const vector<Student>& students) {
    cout << fixed << setprecision(2);

    cout << "\\nНайменший середній бал: "
         << minimumAverage(students) << '\\n';

    const GradeCounts c = countGoodGrades(students);

    cout << "Кількість оцінок 'добре' (4) з предметів:\\n"
         << "Фізика: " << c.physics << '\\n'
         << "Математика: " << c.mathematics << '\\n'
         << "Програмування: " << c.programming << '\\n'
         << "Чисельні методи: " << c.numericalMethods << '\\n'
         << "Педагогіка: " << c.pedagogy << '\\n';
}

int main() {
    const vector<Student> students = createStudents();

    printStudents(students);
    printResults(students);

    return 0;
}
