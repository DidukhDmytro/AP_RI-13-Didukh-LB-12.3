#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <iomanip>

using namespace std;

enum Specialty {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMY,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

const char* specialtyToStr(Specialty sp) {
    switch (sp) {
        case COMPUTER_SCIENCE: return "Комп'ютерні науки";
        case INFORMATICS: return "Інформатика";
        case MATH_ECONOMY: return "Математика та економіка";
        case PHYSICS_INFORMATICS: return "Фізика та інформатика";
        case LABOR_TRAINING: return "Трудове навчання";
        default: return "Невідомо";
    }
}

union ThirdGrade {
    int programming;
    int numerical_methods;
    int pedagogy;
};

struct StudentB {
    char surname[50];
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade third;
};

void createFileB(const string& filename, int count) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cerr << "Помилка створення файлу\n";
        return;
    }
    for (int i = 0; i < count; ++i) {
        StudentB st;
        cout << "Студент #" << i+1 << "\n";
        cout << "Прізвище: "; cin >> st.surname;
        cout << "Курс: "; cin >> st.course;

        int sp;
        do {
            cout << "Спеціальність (0-КН,1-Інформатика,2-Математика,3-Фізика,4-Трудове): ";
            cin >> sp;
        } while (sp < 0 || sp > 4);
        st.specialty = static_cast<Specialty>(sp);

        cout << "Оцінка з фізики: "; cin >> st.physics;
        cout << "Оцінка з математики: "; cin >> st.math;

        switch (st.specialty) {
            case COMPUTER_SCIENCE:
                cout << "Оцінка з програмування: ";
                cin >> st.third.programming;
                break;
            case INFORMATICS:
                cout << "Оцінка з чисельних методів: ";
                cin >> st.third.numerical_methods;
                break;
            default:
                cout << "Оцінка з педагогіки: ";
                cin >> st.third.pedagogy;
        }

        fout.write(reinterpret_cast<char*>(&st), sizeof(st));
    }
    fout.close();
}

void printHeaderB() {
    cout << setw(4) << "№" << setw(15) << "Прізвище" << setw(7) << "Курс" << setw(25) << "Спеціальність"
         << setw(8) << "Фізика" << setw(8) << "Матем" << setw(12) << "Прогр."
         << setw(15) << "Числ.мет." << setw(10) << "Педагогіка" << "\n";
    cout << string(94, '-') << "\n";
}

void printStudentB(const StudentB& st, int idx) {
    cout << setw(4) << idx << setw(15) << st.surname << setw(7) << st.course << setw(25) << specialtyToStr(st.specialty)
         << setw(8) << st.physics << setw(8) << st.math;

    switch (st.specialty) {
        case COMPUTER_SCIENCE:
            cout << setw(12) << st.third.programming << setw(15) << "" << setw(10) << "";
            break;
        case INFORMATICS:
            cout << setw(12) << "" << setw(15) << st.third.numerical_methods << setw(10) << "";
            break;
        default:
            cout << setw(12) << "" << setw(15) << "" << setw(10) << st.third.pedagogy;
    }
    cout << "\n";
}

void printFileB(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу\n";
        return;
    }
    printHeaderB();
    StudentB st;
    int idx = 1;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(st))) {
        printStudentB(st, idx++);
    }
    fin.close();
}

int countExcellentStudentsB(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу\n";
        return -1;
    }
    int count = 0;
    StudentB st;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(st))) {
        int thirdGrade = 0;
        switch (st.specialty) {
            case COMPUTER_SCIENCE: thirdGrade = st.third.programming; break;
            case INFORMATICS: thirdGrade = st.third.numerical_methods; break;
            default: thirdGrade = st.third.pedagogy;
        }
        if (st.physics == 5 && st.math == 5 && thirdGrade == 5)
            ++count;
    }
    fin.close();
    return count;
}

double percentPhysicsFiveB(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу\n";
        return -1.0;
    }
    int total = 0;
    int physicsFive = 0;
    StudentB st;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(st))) {
        ++total;
        if (st.physics == 5)
            ++physicsFive;
    }
    fin.close();
    if (total == 0) return 0.0;
    return (double)physicsFive * 100 / total;
}

void menuB() {
    string filename;
    while (true) {
        cout << "\nМеню рівня В:\n";
        cout << "1. Створити файл студентів\n";
        cout << "2. Вивести файл\n";
        cout << "3. Обчислити кількість студентів \"відмінників\"\n";
        cout << "4. Обчислити процент студентів з оцінкою 5 з фізики\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        int choice;
        cin >> choice;
        switch (choice) {
            case 1: {
                cout << "Введіть ім'я файлу: ";
                cin >> filename;
                int n;
                cout << "Кількість студентів: ";
                cin >> n;
                createFileB(filename, n);
                break;
            }
            case 2:
                if (filename.empty()) {
                    cout << "Спочатку створіть файл (пункт 1)\n";
                    break;
                }
                printFileB(filename);
                break;
            case 3:
                if (filename.empty()) {
                    cout << "Спочатку створіть файл (пункт 1)\n";
                    break;
                }
                cout << "Кількість відмінників: " << countExcellentStudentsB(filename) << "\n";
                break;
            case 4:
                if (filename.empty()) {
                    cout << "Спочатку створіть файл (пункт 1)\n";
                    break;
                }
                cout << "Процент студентів з 5 з фізики: " << percentPhysicsFiveB(filename) << "%\n";
                break;
            case 0:
                cout << "Вихід з програми.\n";
                return;
            default:
                cout << "Невірний вибір, спробуйте знову.\n";
        }
    }
}

int main() {
    menuB();
    return 0;
}
