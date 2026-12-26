#include "Person.h"
#include "Student.h"
#include "Professor.h"
#include <iostream>
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");

    Person** objects = new Person * [2];
    int capacity = 2;
    int count = 0;
    int choice = 0;

    try {
        while (choice != 5) {
            std::cout << "\n1. Ввести студента\n"
                << "2. Ввести преподавателя\n"
                << "3. Вывести список студентов\n"
                << "4. Вывести список преподавателей\n"
                << "5. Закончить работу\n"
                << "Выбор: ";
            std::cin >> choice;
            std::cin.ignore();

            if (choice == 1 || choice == 2) {
                if (count == capacity) {
                    capacity *= 2;
                    Person** tmp = new Person * [capacity];
                    for (int i = 0; i < count; ++i)
                        tmp[i] = objects[i];
                    delete[] objects;
                    objects = tmp;
                }

                if (choice == 1) {
                    char name[256];
                    int course, group;
                    std::cout << "ФИО: ";
                    std::cin.getline(name, 256);
                    std::cout << "Курс: ";
                    std::cin >> course;
                    std::cout << "Группа: ";
                    std::cin >> group;
                    std::cin.ignore();
                    objects[count++] = new Student(name, course, group);
                }
                else {
                    char name[256], dept[256];
                    std::cout << "ФИО: ";
                    std::cin.getline(name, 256);
                    std::cout << "Кафедра: ";
                    std::cin.getline(dept, 256);
                    objects[count++] = new Professor(name, dept);
                }
            }
            else if (choice == 3) {
                bool found = false;
                for (int i = 0; i < count; ++i) {
                    if (dynamic_cast<Student*>(objects[i])) {
                        objects[i]->print();
                        found = true;
                    }
                }
                if (!found)
                    std::cout << "Студентов нет.\n";
            }
            else if (choice == 4) {
                bool found = false;
                for (int i = 0; i < count; ++i) {
                    if (dynamic_cast<Professor*>(objects[i])) {
                        objects[i]->print();
                        found = true;
                    }
                }
                if (!found)
                    std::cout << "Преподавателей нет.\n";
            }
        }
    }
    catch (const char* msg) {
        std::cout << "Ошибка: " << msg << '\n';
    }

    for (int i = 0; i < count; ++i)
        delete objects[i];
    delete[] objects;

    return 0;
}