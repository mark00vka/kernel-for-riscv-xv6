//
// Created by markovka on 3/9/26.
//

#include "../h/Console.h"

_buffer* _console::inputBuffer = nullptr;
_buffer* _console::outputBuffer = nullptr;

_console & _console::getInstance() {
    static _console instance;
    return instance;
}

_console::_console() {
    inputBuffer = new _buffer();
    outputBuffer = new _buffer();
}

void _console::putc(char c) {
    outputBuffer->put(c);
    if (*(volatile uint8*) CONSOLE_STATUS & CONSOLE_TX_STATUS_BIT) {
        char c = outputBuffer->get();
        *(volatile char*) CONSOLE_TX_DATA = c;
    }
}

char _console::getc() {
    return inputBuffer->get();
}

void _console::handler() {
    while (*(volatile uint8*) CONSOLE_STATUS & CONSOLE_RX_STATUS_BIT) {
        char c = *(volatile char*) CONSOLE_RX_DATA;
        inputBuffer->put(c);
    }
    while (*(volatile uint8*) CONSOLE_STATUS & CONSOLE_TX_STATUS_BIT && outputBuffer->size() > 0) {
        char c = outputBuffer->get();
        *(volatile char*) CONSOLE_TX_DATA = c;
    }
}

