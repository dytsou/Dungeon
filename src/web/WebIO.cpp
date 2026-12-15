#include <emscripten.h>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <streambuf>
#include <string>
#include "WebIO.h"
#include "../Console.h"

EM_JS(void, js_write, (const char* s), {
    Module.onOutput(UTF8ToString(s));
});

EM_JS(void, js_clear, (), {
    Module.onClear();
});

EM_ASYNC_JS(char*, js_read_line, (), {
    const text = await Module.readLine();
    return stringToNewUTF8(text + "\n");
});

EM_ASYNC_JS(void, js_read_key, (), {
    await Module.readKey();
});

EM_JS(void, js_save, (const char* s), {
    Module.saveGame(UTF8ToString(s));
});

EM_JS(char*, js_load, (), {
    const s = Module.loadGame();
    return (s === null || s === undefined) ? 0 : stringToNewUTF8(s);
});

EM_JS(void, js_clear_save, (), {
    Module.clearGame();
});

namespace {

class OutBuf : public std::streambuf {
public:
    void flush(){
        if(!pending_.empty()){
            js_write(pending_.c_str());
            pending_.clear();
        }
    }
protected:
    int_type overflow(int_type c) override {
        if(!traits_type::eq_int_type(c, traits_type::eof()))
            pending_.push_back(traits_type::to_char_type(c));
        return traits_type::not_eof(c);
    }
    std::streamsize xsputn(const char* s, std::streamsize n) override {
        pending_.append(s, static_cast<std::string::size_type>(n));
        return n;
    }
    int sync() override {
        flush();
        return 0;
    }
private:
    std::string pending_;
};

OutBuf g_out;

class InBuf : public std::streambuf {
public:
    std::function<void()> beforeInput;

    void discard(){
        setg(nullptr, nullptr, nullptr);
    }
protected:
    int_type underflow() override {
        if(gptr() && gptr() < egptr())
            return traits_type::to_int_type(*gptr());
        g_out.flush();
        if(beforeInput) beforeInput();
        char* raw = js_read_line();
        line_ = raw;
        std::free(raw);
        setg(&line_[0], &line_[0], &line_[0] + line_.size());
        return traits_type::to_int_type(*gptr());
    }
private:
    std::string line_;
};

InBuf g_in;

}

void webInstall(){
    std::cout.rdbuf(&g_out);
    std::cin.rdbuf(&g_in);
}

void webSetBeforeInputHook(std::function<void()> hook){
    g_in.beforeInput = hook;
}

void webStoreSave(const std::string& text){
    js_save(text.c_str());
}

bool webLoadSave(std::string& out){
    char* raw = js_load();
    if(!raw) return false;
    out = raw;
    std::free(raw);
    return true;
}

void webClearSave(){
    js_clear_save();
}

// Same contract as the terminal version in Console.cpp.
void clearScreen(){
    std::cout.flush();
    js_clear();
}

void pauseScreen(){
    std::cout << "Press any key to continue . . ." << std::flush;
    g_in.discard();
    js_read_key();
    std::cout << std::endl;
}
