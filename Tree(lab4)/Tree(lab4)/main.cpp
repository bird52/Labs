#include "TreeContainer.h"
#include "ForestTree.h"
#include "FruitTree.h"
#include <iostream>
#include <clocale>
#include <string>

int main() {
    setlocale(LC_ALL, "Russian");

    TreeContainer container;
    int choice = 0;

    try {
        while (choice != 7) {
            std::cout << "\n1. Загрузить деревья из файла\n"
                << "2. Вывести все деревья\n"
                << "3. Вывести деревья (сортировка: название ↑, возраст ↓)\n"
                << "4. Количество лиственных / хвойных\n"
                << "5. Количество лесных / плодовых\n"
                << "6. Очистить контейнер\n"
                << "7. Закончить работу\n"
                << "Выбор: ";
            std::cin >> choice;

            switch (choice) {
            case 1: {
                container.load_from_file("trees.txt");
                std::cout << "Загружено деревьев: " << container.size() << "\n";
                break;
            }
            case 2: {
                container.print_all();
                break;
            }
            case 3: {
                container.print_sorted();
                break;
            }
            case 4: {
                std::cout << "Лиственных: "
                    << container.count_by_type(Tree_type::DECIDUOUS) << "\n";
                std::cout << "Хвойных: "
                    << container.count_by_type(Tree_type::CONIFEROUS) << "\n";
                break;
            }
            case 5: {
                std::cout << "Лесных: "
                    << container.count_by_kind("forest") << "\n";
                std::cout << "Плодовых: "
                    << container.count_by_kind("fruit") << "\n";
                break;
            }
            case 6: {
                container.clear();
                std::cout << "Контейнер очищен.\n";
                break;
            }
            case 7: {
                break;
            }
            default: {
                std::cout << "Неверный выбор.\n";
                break;
            }
            }
        }
    }
    catch (const char* msg) {
        std::cout << "Ошибка: " << msg << '\n';
    }

    return 0;
}