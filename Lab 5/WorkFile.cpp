#include "WorkFile.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

// Создание бинарного файла со случайными числами.
int WorkFile::CreateBinFile(const std::string& file_name, int n) {
  std::ofstream file(file_name, std::ios::binary);

  if (!file) {
    return 1;
  }

  std::cout << "Исходные числа: ";

  for (int i = 0; i < n; ++i) {
    int number = std::rand() % 10;

    if (!file.write(reinterpret_cast<const char*>(&number), sizeof(number))) {
      return 1;
    }

    std::cout << number << ' ';
  }

  std::cout << '\n';

  file.close();
  return file.fail() ? 1 : 0;
}

// Задание 1. Произведение соседних элементов файла.
int WorkFile::Metod1(const std::string& input_file, const std::string& output_file) {
  std::ifstream input(input_file, std::ios::binary);

  if (!input) {
    return 1;
  }

  std::ofstream output(output_file, std::ios::binary);

  if (!output) {
    return 1;
  }

  int prev = 0;
  int current = 0;

  // Чтение первого числа.
  if (!input.read(reinterpret_cast<char*>(&prev), sizeof(prev))) {
    return 1;
  }

  std::cout << "Результат: ";

  // Чтение и умножение соседних чисел.
  while (input.read(reinterpret_cast<char*>(&current), sizeof(current))) {
    int result = prev * current;

    if (!output.write(reinterpret_cast<const char*>(&result), sizeof(result))) {
      return 1;
    }

    std::cout << result << ' ';

    prev = current;
  }

  std::cout << '\n';

  // Проверка корректности завершения чтения.
  if (input.bad() || !input.eof() || input.gcount() != 0) {
    return 1;
  }

  output.close();
  return output.fail() ? 1 : 0;
}

// Задание 2. Замена минимумов столбцов максимумами строк.
int WorkFile::Metod2(const std::string& file_name, int n) {
  std::ifstream file(file_name, std::ios::binary);

  if (!file) {
    return 1;
  }

  // Создание матрицы, заполненной нулями.
  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));

  // Заполнение матрицы числами из файла.
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int number = 0;

      if (file.read(reinterpret_cast<char*>(&number), sizeof(number))) {
        matrix[i][j] = number;
      } else if (file.bad() || !file.eof() || file.gcount() != 0) {
        return 1;
      }
    }
  }

  file.close();

  // Вывод исходной матрицы.
  std::cout << "\nИсходная матрица:\n";

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << matrix[i][j] << '\t';
    }
    std::cout << '\n';
  }

  // Поиск максимального элемента каждой строки.
  std::vector<int> max_values(n);

  for (int i = 0; i < n; ++i) {
    max_values[i] = matrix[i][0];

    for (int j = 1; j < n; ++j) {
      if (matrix[i][j] > max_values[i]) {
        max_values[i] = matrix[i][j];
      }
    }
  }

  // Поиск и замена минимального элемента каждого столбца.
  for (int j = 0; j < n; ++j) {
    int min_index = 0;

    for (int i = 1; i < n; ++i) {
      if (matrix[i][j] < matrix[min_index][j]) {
        min_index = i;
      }
    }

    matrix[min_index][j] = max_values[j];
  }

  // Вывод преобразованной матрицы.
  std::cout << "\nПреобразованная матрица:\n";

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << matrix[i][j] << '\t';
    }
    std::cout << '\n';
  }

  return 0;
}

// Создание текстового файла со случайными числами.
int WorkFile::CreateTxtFile4(const std::string& file_name, int n) {
  std::ofstream file(file_name);

  if (!file) {
    return 1;
  }

  std::cout << "Исходные числа: ";

  for (int i = 0; i < n; ++i) {
    int number = std::rand() % 10;

    if (!(file << number << '\n')) {
      return 1;
    }

    std::cout << number << ' ';
  }

  std::cout << '\n';

  file.close();
  return file.fail() ? 1 : 0;
}

// Задание 4. Увеличение каждого элемента файла на 1.
int WorkFile::Metod4(const std::string& input_file, const std::string& output_file) {
  std::ifstream input(input_file);

  if (!input) {
    return 1;
  }

  std::ofstream output(output_file);

  if (!output) {
    return 1;
  }

  int number = 0;

  std::cout << "Результат: ";

  while (input >> number) {
    ++number;

    if (!(output << number << '\n')) {
      return 1;
    }

    std::cout << number << ' ';
  }

  std::cout << '\n';

  if (input.bad() || !input.eof()) {
    return 1;
  }

  output.close();
  return output.fail() ? 1 : 0;
}

// Создание текстового файла для задания 5.
int WorkFile::CreateTxtFile5(const std::string& file_name, int n) {
  std::ofstream file(file_name);

  if (!file) {
    return 1;
  }

  std::cout << "Исходные числа:\n";

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int number = std::rand() % 10;

      if (!(file << number << ' ')) {
        return 1;
      }

      std::cout << number << ' ';
    }

    file << '\n';
    std::cout << '\n';
  }

  file.close();
  return file.fail() ? 1 : 0;
}

// Задание 5. Сумма первого и минимального элементов.
int WorkFile::Metod5(const std::string& file_name) {
  std::ifstream file(file_name);

  if (!file) {
    return 1;
  }

  int first = 0;

  // Чтение первого элемента и проверка файла.
  if (!(file >> first)) {
    return 1;
  }

  int min = first;
  int number = 0;

  // Поиск минимального элемента.
  while (file >> number) {
    if (number < min) {
      min = number;
    }
  }

  if (file.bad() || !file.eof()) {
    return 1;
  }

  int sum = first + min;

  std::cout << "Первый элемент: " << first << '\n';
  std::cout << "Минимальный элемент: " << min << '\n';
  std::cout << "Сумма: " << sum << '\n';

  return 0;
}