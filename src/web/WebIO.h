#ifndef WEB_IO_H_INCLUDED
#define WEB_IO_H_INCLUDED

#include <functional>
#include <string>

void webInstall();
void webSetBeforeInputHook(std::function<void()> hook);
void webStoreSave(const std::string &text);
bool webLoadSave(std::string &out);
void webClearSave();

#endif // WEB_IO_H_INCLUDED
