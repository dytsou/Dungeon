#ifndef OUTPUT_H_INCLUDED
#define OUTPUT_H_INCLUDED

#include <iostream>
#include <sstream>

namespace output_detail {

inline void append(std::ostringstream &) {}

template <typename T, typename... Rest> void append(std::ostringstream &os, const T &value, const Rest &...rest) {
  os << value;
  append(os, rest...);
}

} // namespace output_detail

template <typename... Args> void print(const Args &...args) {
  std::ostringstream os;
  output_detail::append(os, args...);
  std::cout << os.str();
}

template <typename... Args> void println(const Args &...args) {
  std::ostringstream os;
  output_detail::append(os, args...);
  std::cout << os.str() << std::endl;
}

#endif // OUTPUT_H_INCLUDED
