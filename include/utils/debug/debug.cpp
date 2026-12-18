
#include "utils/debug/debug.h"
#include "kernel/Ports.hpp"


extern "C" void debug(const char *str) {
    Port8Bit debug_serial_port((uint8_t) 0xE9);
    while (*str) {
        debug_serial_port.Write(*str++);
    }
}