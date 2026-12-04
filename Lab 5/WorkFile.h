#pragma once

#include <string>

class WorkFile {
 public:
  static int CreateBinFile(const std::string& file_name, int n);
  static int Metod1(const std::string& input_file, const std::string& output_file);
  static int Metod2(const std::string& file_name, int n);

  static int CreateTxtFile4(const std::string& file_name, int n);
  static int Metod4(const std::string& input_file, const std::string& output_file);

  static int CreateTxtFile5(const std::string& file_name, int n);
  static int Metod5(const std::string& file_name);
};