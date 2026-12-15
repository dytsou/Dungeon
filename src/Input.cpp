#include "Input.h"
#include <iostream>
#include <limits>
#include <string>

void skipLine() { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }

char readYesNo(char fallback) {
  std::string line;
  std::getline(std::cin, line);
  std::size_t pos = line.find_first_not_of(" \t\r");
  return pos == std::string::npos ? fallback : line[pos];
}
