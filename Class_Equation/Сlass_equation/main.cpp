#include "Equation.h"
#include "Lin_Equation.h"
#include "Square_Equation.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <clocale>

/*У каждого объекта класса должен быть свой уникальный числовой идентификатор,
	не изменяющийся после создания объекта.

		Создать массив, состоящий из объектов обоих типов.
		При помощи одного цикла вывести в файл каждое из получившихся уравнений а также корни этих уравнений.
		Если решений нет, то вывести соответствующее сообщение об этом.
		В массиве также предусмотреть выполнение следующих запросов :
		1. Посчитать количество линейных / квадратичных уравнений.
		2. Найти все уравнения, которые не имеют решений.
		3. Найти все уравнения, у которых значение выражения в точке х равно значению у, х и у вводятся с клавиатуры.
		4. Найти все линейные уравнения у которых b > k, отсортировать их по убыванию коэффициента b.
		5. Найти все квадратичные уравнения, которые
		представляют из себя полный квадрат.Отсортировать их по возрастанию старшего коэффициента.
		Результаты вывести на экран в форме удобной для чтения(для запросов использовать меню).
	Предусмотреть ситуации, когда пользователь вводит некорректные данные.*/

void sort_lin(Lin_Equation* sel[], int n) {
	for (int i = 1; i < n; ++i) {
		Lin_Equation* key = sel[i];
		int j = i - 1;
		while (j >= 0 && sel[j]->get_b() < key->get_b()) {
			sel[j + 1] = sel[j];
			--j;
		}
		sel[j + 1] = key;
	}
}

void sort_square(Square_Equation* sel[], int n) {
	for (int i = 1; i < n; ++i) {
		Square_Equation* key = sel[i];
		int j = i - 1;
		while (j >= 0 && sel[j]->get_a() > key->get_a()) {
			sel[j + 1] = sel[j];
			--j;
		}
		sel[j + 1] = key;
	}
}

void writeToFile(Equation* arr[], int count, const char* filename) {
	try {
		std::ofstream file(filename);
		if (!file.good()) { throw "not good\n"; }
		if (!file) throw " error\n";
		for (int i = 0; i < count; ++i) {
			arr[i]->print(file);
			file << " | ";
			arr[i]->solve(file);
			file << '\n';
		}
		file.close();
		std::cout << "Записано в equations.txt\n";
	}
	catch (const char* msg) {
		std::cout << "Ошибка файла: " << msg << '\n';
	}
}

void count_equation(Equation* arr[], int count) {
	int lin = 0;
	int sq = 0;
	for (int i = 0; i < count; ++i) {
		if (dynamic_cast<Lin_Equation*>(arr[i])) {
			++lin;
		}
		else if (dynamic_cast<Square_Equation*>(arr[i])) {
			++sq;
		}
	}
	std::cout << "Линейных: " << lin << ", квадратных: " << sq << '\n';
}

void no_solution(Equation* arr[], int count)
{
	for (int i = 0; i < count; ++i) {
		Lin_Equation* lin = dynamic_cast<Lin_Equation*>(arr[i]);
		Square_Equation* sq = dynamic_cast<Square_Equation*>(arr[i]);
		bool no = false;
		if (lin) {
			no = (lin->get_k() == 0 && lin->get_b() != 0);
		}
		else if (sq) {
			double d = static_cast<double>(sq->get_b()) * sq->get_b()
				- 4.0 * sq->get_a() * sq->get_c();
			no = (d < 0);
		}
		if (no) {
			arr[i]->print(std::cout);
			std::cout << " | ";
			arr[i]->solve(std::cout);
			std::cout << '\n';
		}
	}
}

void find_xy(Equation* arr[], int count) {
	double x, y;
	std::cout << "x = "; std::cin >> x;
	std::cout << "y = "; std::cin >> y;

	std::cout << "\nРезультаты:\n";
	for (int i = 0; i < count; ++i) {
		Lin_Equation* lin = dynamic_cast<Lin_Equation*>(arr[i]);
		Square_Equation* sq = dynamic_cast<Square_Equation*>(arr[i]);
		double val = 0;

		if (lin) val = lin->get_k() * x + lin->get_b();
		else if (sq) val = sq->get_a() * x * x + sq->get_b() * x + sq->get_c();

		if (val == y) {
			arr[i]->print(std::cout);
			std::cout << " | f(" << x << ")=" << val << "\n";
		}
	}
}

void query_lin(Equation* arr[], int count) {
	Lin_Equation* sel[100]{};
	int n = 0;

	for (int i = 0; i < count; ++i) {
		Lin_Equation* t = dynamic_cast<Lin_Equation*>(arr[i]);
		if (t && t->get_b() > t->get_k()) sel[n++] = t;
	}

	sort_lin(sel, n);

	std::cout << "\nЛинейные с b > k:\n";
	for (int i = 0; i < n; ++i) {
		sel[i]->print(std::cout);
		std::cout << " | ";
		sel[i]->solve(std::cout);
		std::cout << "\n";
	}
}

void query_square(Equation* arr[], int count) {
	Square_Equation* sel[100]{};
	int n = 0;

	for (int i = 0; i < count; ++i) {
		Square_Equation* t = dynamic_cast<Square_Equation*>(arr[i]);
		if (t) {
			int a = t->get_a();
			int b = t->get_b();
			int c = t->get_c();
			if (a > 0) {
				int d = b * b - 4 * a * c;
				if (d >= 0) {
					int ra = static_cast<int>(std::sqrt(static_cast<double>(a)));
					int rd = static_cast<int>(std::sqrt(static_cast<double>(d)));
					if (ra * ra == a && rd * rd == d) {
						sel[n++] = t;
					}
				}
			}
		}
	}

	sort_square(sel, n);

	std::cout << "\nПолный квадрат:\n";
	for (int i = 0; i < n; ++i) {
		sel[i]->print(std::cout);
		std::cout << " | ";
		sel[i]->solve(std::cout);
		std::cout << "\n";
	}
}

int main() {
	setlocale(LC_ALL, "Russian");

	Equation* arr[100]{};
	int count = 0;
	try {
		//kx+b=0
		arr[count++] = new Lin_Equation(2, 4);
		arr[count++] = new Lin_Equation(0, 5);
		arr[count++] = new Lin_Equation(3, 0);
		arr[count++] = new Lin_Equation(-5, 7);

		//ax^2+bx+c=0
		arr[count++] = new Square_Equation(1, -3, 2);
		arr[count++] = new Square_Equation(1, 2, 1);
		arr[count++] = new Square_Equation(1, 0, 1);
		arr[count++] = new Square_Equation(4, 4, 1);

		writeToFile(arr, count, "equations.txt");
		int choice = 0;
		while (choice != 6) {
			std::cout << "\n1. Количество линейных / квадратных уравнений\n"
				<< "2 Найти уравнения без решений\n"
				<< "3 Найти уравнения, где f(x) = y\n"
				<< "4 Линейные с b > k (по убыванию b)\n"
				<< "5 Квадратные — полный квадрат (по возрастанию a)\n"
				<< "6 Закончить работу\n"
				<< "Выбор: ";
			std::cin >> choice;

			switch (choice) {
			case 1:
				count_equation(arr, count);
				break;
			case 2:
				no_solution(arr, count);
				break;
			case 3:
				find_xy(arr, count);
				break;
			case 4:
				query_lin(arr, count);
				break;
			case 5:
				query_square(arr, count);
				break;
			case 6:
				std::cout << "Работа завершена.\n";
				break;
			default:
				std::cout << "Неверный пункт меню.\n";
				break;
			}
		}
	}
	catch (const char* msg) {
		std::cout << "Ошибка: " << msg << '\n';
	}

	for (int i = 0; i < count; ++i) {
		delete arr[i];
	}

	return 0;
}