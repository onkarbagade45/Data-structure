#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Student {
    int roll;
    std::string name;
    std::string program;
    double marks;
};

void display(const std::vector<Student>& students) {
    if (students.empty()) { std::cout << "No student records.\n"; return; }
    for (const auto& s : students)
        std::cout << s.roll << " | " << s.name << " | " << s.program << " | " << s.marks << '\n';
}

int main() {
    std::vector<Student> students;
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n1 Add  2 Update  3 Delete  4 Display  5 Search by roll"
                     "\n6 Sort/merit list  7 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1 || choice == 2) {
            Student s{};
            if (choice == 2) {
                std::cout << "Roll number to update: "; std::cin >> s.roll;
                auto it = std::find_if(students.begin(), students.end(), [&](const Student& x) { return x.roll == s.roll; });
                if (it == students.end()) { std::cout << "Student not found.\n"; continue; }
                s.roll = it->roll;
                std::cout << "Name: "; std::getline(std::cin >> std::ws, s.name);
                std::cout << "Program: "; std::getline(std::cin, s.program);
                std::cout << "Total marks: "; std::cin >> s.marks;
                *it = s;
            } else {
                std::cout << "Roll number: "; std::cin >> s.roll;
                if (std::any_of(students.begin(), students.end(), [&](const Student& x) { return x.roll == s.roll; })) {
                    std::cout << "Roll number already exists.\n"; continue;
                }
                std::cout << "Name: "; std::getline(std::cin >> std::ws, s.name);
                std::cout << "Program: "; std::getline(std::cin, s.program);
                std::cout << "Total marks: "; std::cin >> s.marks;
                students.push_back(s);
            }
        } else if (choice == 3) {
            int roll; std::cout << "Roll number: "; std::cin >> roll;
            auto it = std::find_if(students.begin(), students.end(), [=](const Student& s) { return s.roll == roll; });
            if (it == students.end()) std::cout << "Student not found.\n"; else students.erase(it);
        } else if (choice == 4) display(students);
        else if (choice == 5) {
            int roll; std::cout << "Roll number: "; std::cin >> roll;
            auto it = std::find_if(students.begin(), students.end(), [=](const Student& s) { return s.roll == roll; });
            if (it == students.end()) std::cout << "Student not found.\n"; else display({*it});
        } else if (choice == 6) {
            int key; std::cout << "Sort by 1 roll, 2 name, 3 marks: "; std::cin >> key;
            auto sorted = students;
            if (key == 1) std::sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) { return a.roll < b.roll; });
            else if (key == 2) std::sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) { return a.name < b.name; });
            else if (key == 3) std::sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) { return a.marks > b.marks; });
            else { std::cout << "Invalid sort key.\n"; continue; }
            display(sorted);
        } else if (choice != 7) std::cout << "Invalid choice.\n";
    }
}
