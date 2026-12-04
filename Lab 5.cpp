#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

#include "WorkFile.h"

int main() {
  setlocale(LC_ALL, "ru_RU.UTF-8");
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  WorkFile obj;
  int action;
  std::string line;

  while (true) {
    std::cout << "================================\n";
    std::cout << "1. Задание 1\n";
    std::cout << "2. Задание 2\n";
    std::cout << "4. Задание 4\n";
    std::cout << "5. Задание 5\n";
    std::cout << "0. Выход\n";
    std::cout << "================================\n";
    std::cout << "Выберите номер задания: ";

    // Проверка ввода номера задания.
    if (!std::getline(std::cin, line)) {
      return 0;
    }

    std::istringstream input(line);
    char extra;

    if (!(input >> action) || (input >> extra)) {
      std::cout << "Ошибка! Введите целое число.\n";
      continue;
    }

    switch (action) {
      case 1: {
        int n;

        std::cout << "\nЗадание 1\n";
        std::cout << "Произведение соседних элементов файла.\n";

        // Проверка количества элементов.
        while (true) {
          std::cout << "Введите количество элементов (2-100): ";

          if (!std::getline(std::cin, line)) {
            return 0;
          }

          std::istringstream count_input(line);

          if ((count_input >> n) && !(count_input >> extra) &&
              n >= 2 && n <= 100) {
            break;
          }

          std::cout << "Ошибка! Введите целое число от 2 до 100.\n";
        }

        // Создание исходного файла.
        if (obj.CreateBinFile("input.bin", n) != 0) {
          std::cout << "Ошибка создания файла.\n";
          break;
        }

        // Выполнение задания.
        if (obj.Metod1("input.bin", "output.bin") != 0) {
          std::cout << "Ошибка обработки файла.\n";
          break;
        }

        break;
      }
      case 2: {
        int count;
        int n;

        std::cout << "\nЗадание 2\n";
        std::cout << "Замена минимумов столбцов максимумами строк.\n";

        // Проверка количества элементов файла.
        while (true) {
          std::cout << "Введите количество элементов (1-100): ";

          if (!std::getline(std::cin, line)) {
            return 0;
          }

          std::istringstream count_input(line);

          if ((count_input >> count) && !(count_input >> extra) &&
              count >= 1 && count <= 100) {
            break;
          }

          std::cout << "Ошибка! Введите целое число от 1 до 100.\n";
        }

        // Проверка размерности матрицы.
        while (true) {
          std::cout << "Введите размерность матрицы (1-10): ";

          if (!std::getline(std::cin, line)) {
            return 0;
          }

          std::istringstream size_input(line);

          if ((size_input >> n) && !(size_input >> extra) &&
              n >= 1 && n <= 10) {
            break;
          }

          std::cout << "Ошибка! Введите целое число от 1 до 10.\n";
        }

        // Информация о заполнении матрицы.
        if (count < n * n) {
          std::cout << "Недостающие элементы будут заполнены нулями.\n";
        } else if (count > n * n) {
          std::cout << "Лишние элементы файла не будут использованы.\n";
        }

        // Использование метода создания файла из задания 1.
        if (obj.CreateBinFile("input2.bin", count) != 0) {
          std::cout << "Ошибка создания файла.\n";
          break;
        }

        // Выполнение задания.
        if (obj.Metod2("input2.bin", n) != 0) {
          std::cout << "Ошибка обработки файла.\n";
          break;
        }

        break;
      }

      case 4: {
        int n;

        std::cout << "\nЗадание 4\n";
        std::cout << "Увеличение каждого элемента файла на 1.\n";

        // Проверка количества элементов.
        while (true) {
          std::cout << "Введите количество элементов (1-100): ";

          if (!std::getline(std::cin, line)) {
            return 0;
          }

          std::istringstream count_input(line);

          if ((count_input >> n) && !(count_input >> extra) &&
              n >= 1 && n <= 100) {
            break;
          }

          std::cout << "Ошибка! Введите целое число от 1 до 100.\n";
        }

        // Создание исходного текстового файла.
        if (obj.CreateTxtFile4("input4.txt", n) != 0) {
          std::cout << "Ошибка создания файла.\n";
          break;
        }

        // Выполнение задания.
        if (obj.Metod4("input4.txt", "output4.txt") != 0) {
          std::cout << "Ошибка обработки файла.\n";
          break;
        }

        break;
      }
      case 5: {
        int n;

        std::cout << "\nЗадание 5\n";
        std::cout << "Сумма первого и минимального элементов.\n";

        // Проверка размерности.
        while (true) {
          std::cout << "Введите размерность (2-10): ";

          if (!std::getline(std::cin, line)) {
            return 0;
          }

          std::istringstream count_input(line);

          if ((count_input >> n) && !(count_input >> extra) &&
              n >= 2 && n <= 10) {
            break;
          }

          std::cout << "Ошибка! Введите целое число от 2 до 10.\n";
        }

        // Создание исходного текстового файла.
        if (obj.CreateTxtFile5("input5.txt", n) != 0) {
          std::cout << "Ошибка создания файла.\n";
          break;
        }

        // Выполнение задания.
        if (obj.Metod5("input5.txt") != 0) {
          std::cout << "Ошибка обработки файла.\n";
          break;
        }

        break;
      }

      case 0:
        std::cout << "Работа программы завершена.\n";
        return 0;

      default:
        std::cout << "Ошибка! Такого задания нет.\n";
        break;
    }
  }

  return 0;
}