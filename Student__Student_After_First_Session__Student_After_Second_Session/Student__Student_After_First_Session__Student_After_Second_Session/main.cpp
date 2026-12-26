#include "Student.h"
#include "Student_After_First_Session.h"
#include "Student_After_Second_Session.h"
#include <iostream>
#include <clocale>
#include <string>

int main()
{
	setlocale(LC_ALL, "Russian");

	Student* students[100];
	int count = 0;
	int choice = 0;

	try {
		while (choice != 6) {
			std::cout << "\n1. Добавить студента после 1 сессии\n"
				<< "2. Добавить студента после 2 сессии\n"
				<< "3. Вывести всех студентов\n"
				<< "4. Средний балл в группе (после 1 сессии)\n"
				<< "5. Средний балл в группе (за год)\n"
				<< "6. Закончить работу\n"
				<< "Выбор: ";
			std::cin >> choice;
			std::cin.ignore();

			if (choice == 1) {
				std::string name;
				int course, group, record_book;
				int g[4];

				std::cout << "ФИО: ";
				std::getline(std::cin, name);
				std::cout << "Курс: ";
				std::cin >> course;
				std::cout << "Группа: ";
				std::cin >> group;
				std::cout << "Номер зачётки: ";
				std::cin >> record_book;
				std::cout << "Введите 4 оценки (1-5): ";
				for (int i = 0; i < 4; ++i) {
					std::cin >> g[i];
				}
				std::cin.ignore();

				students[count++] = new Student_After_First_Session(name, course, group, record_book, g);
				std::cout << "Студент добавлен.\n";
			}
			else if (choice == 2) {
				std::string name;
				int course, group, record_book;
				int g1[4], g2[5];

				std::cout << "ФИО: ";
				std::getline(std::cin, name);
				std::cout << "Курс: ";
				std::cin >> course;
				std::cout << "Группа: ";
				std::cin >> group;
				std::cout << "Номер зачётки: ";
				std::cin >> record_book;

				std::cout << "Введите 4 оценки за 1 сессию (1-5): ";
				for (int i = 0; i < 4; ++i) {
					std::cin >> g1[i];
				}
				std::cout << "Введите 5 оценок за 2 сессию (1-5): ";
				for (int i = 0; i < 5; ++i) {
					std::cin >> g2[i];
				}
				std::cin.ignore();

				students[count++] = new Student_After_Second_Session(name, course, group, record_book, g1, g2);
				std::cout << "Студент добавлен.\n";
			}
			else if (choice == 3) {
				if (count == 0) {
					std::cout << "Студентов нет.\n";
				}
				else {
					for (int i = 0; i < count; ++i) {
						std::cout << *students[i] << " | Средний балл: " << students[i]->average() << "\n";
					}
				}
			}
			else if (choice == 4) {
				int group;
				std::cout << "Введите группу: ";
				std::cin >> group;
				std::cin.ignore();

				double sum = 0;
				int n = 0;
				for (int i = 0; i < count; ++i) {
					if (students[i]->get_group() == group) {
						Student_After_First_Session* s = dynamic_cast<Student_After_First_Session*>(students[i]);
						if (s) {
							sum += s->average();
							++n;
						}
					}
				}
				if (n == 0) {
					std::cout << "В этой группе нет студентов после 1 сессии.\n";
				}
				else {
					std::cout << "Средний балл после 1 сессии: " << sum / n << "\n";
				}
			}
			else if (choice == 5) {
				int group;
				std::cout << "Введите группу: ";
				std::cin >> group;
				std::cin.ignore();

				double sum = 0;
				int n = 0;
				for (int i = 0; i < count; ++i) {
					if (students[i]->get_group() == group) {
						Student_After_Second_Session* s = dynamic_cast<Student_After_Second_Session*>(students[i]);
						if (s) {
							sum += s->average();
							++n;
						}
					}
				}
				if (n == 0) {
					std::cout << "В этой группе нет студентов после 2 сессии.\n";
				}
				else {
					std::cout << "Средний балл за год: " << sum / n << "\n";
				}
			}
		}
	}
	catch (const char* msg) {
		std::cout << msg << '\n';
	}

	for (int i = 0; i < count; ++i) {
		delete students[i];
	}

	return 0;
}