#include "Input.h"
#include <climits>
#include <cstdlib>
#include <iostream>

namespace {

std::size_t firstNonSpace(const std::string &s) { return s.find_first_not_of(" \t\r"); }

} // namespace

std::string readLine() {
  std::string line;
  if (!std::getline(std::cin, line)) {
#ifndef __EMSCRIPTEN__
    std::exit(0);
#endif
  }
  return line;
}

char readChar() {
  for (;;) {
    std::string line = readLine();
    std::size_t pos = firstNonSpace(line);
    if (pos != std::string::npos)
      return line[pos];
  }
}

std::string readWord() {
  for (;;) {
    std::string line = readLine();
    std::size_t pos = firstNonSpace(line);
    if (pos == std::string::npos)
      continue;
    std::size_t end = line.find_first_of(" \t\r", pos);
    return line.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
  }
}

int readCount() {
  std::string line = readLine();
  std::size_t pos = firstNonSpace(line);
  if (pos == std::string::npos)
    return 0;
  long value = std::strtol(line.c_str() + pos, nullptr, 10);
  if (value <= 0)
    return 0;
  return value > INT_MAX ? INT_MAX : static_cast<int>(value);
}

char readYesNo(char fallback) {
  std::string line = readLine();
  std::size_t pos = firstNonSpace(line);
  return pos == std::string::npos ? fallback : line[pos];
}
