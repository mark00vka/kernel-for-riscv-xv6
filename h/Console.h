#ifndef _CONSOLE_H
#define _CONSOLE_H

#include "Buffer.h"


class _console {
public:
    static _console& getInstance();

    void putc(char c);
    char getc();

    static void handler();

private:
    _console();
    _console(_console&) = delete;
    _console& operator=(_console&) = delete;

    static Buffer* inputBuffer;
    static Buffer* outputBuffer;
};


#endif