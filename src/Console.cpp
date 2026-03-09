//
// Created by markovka on 3/9/26.
//

#include "../h/Console.h"

_console & _console::getInstance() {
    static _console instance;
    return instance;
}

void _console::putc(char c) {

}

char _console::getc() {
    return 0;
}

void _console::handler() {
}

_console::_console() {
}
