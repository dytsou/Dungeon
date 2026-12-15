#ifndef INPUT_H_INCLUDED
#define INPUT_H_INCLUDED

#include <string>

std::string readLine();
char readChar();
std::string readWord();
int readCount();
char readYesNo(char fallback = 'Y');

#endif // INPUT_H_INCLUDED
