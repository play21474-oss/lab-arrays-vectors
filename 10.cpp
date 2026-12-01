#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Student {
    std::string lastName; 
    std::string firstName;
    int age;      
    double gpa;   
};

void printStudents(const std::vector<Student>& students, const std::string& title) {
    std::cout << "=== " << title << " ===\n";
    for (const auto& s : students) {
        std::cout << s.lastName << " " << s.firstName 
                  << " | Возраст: " << s.age 
                  << " | Средний балл: " << s.gpa << "\n";
    }
    std::cout << "\n";
}

int main() {
    int n;
    std::cout << "Введите количество студентов: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Список студентов пуст.\n";
        return 0;
    }

    std::vector<Student> students(n);


    for (int i = 0; i < n; ++i) {
        std::cout << "\nСтудент №" << i + 1 << ":\n";
        std::cout << "Фамилия: ";
        std::cin >> students[i].lastName;
        std::cout << "Имя: ";
        std::cin >> students[i].firstName;
        std::cout << "Возраст: ";
        std::cin >> students[i].age;
        std::cout << "Средний балл: ";
        std::cin >> students[i].gpa;
    }

    std::cout << "\n";

    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.gpa > b.gpa;
    });
    printStudents(students, "По среднему баллу (убывание)");

    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.lastName != b.lastName) {
            return a.lastName < b.lastName;
        }
        return a.firstName < b.firstName;
    });
    printStudents(students, "По фамилии и имени (алфавит)");

    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.age != b.age) {
            return a.age < b.age;
        }
        return a.gpa > b.gpa;
    });
    printStudents(students, "По возрасту и среднему баллу");

    return 0;
}