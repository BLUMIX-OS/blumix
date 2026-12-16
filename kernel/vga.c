
#include "kernel/vga.h"

#include <stdint.h>

static int cursor_x = 0;
static int cursor_y = 0;
void kprint(const char* str, enum VGA_colors color) {
    volatile uint16_t* memoryVga = (volatile uint16_t*)VGA_MEMORY;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_x = 0;
            cursor_y++;
            continue;
        }

        int index = cursor_y * VGA_WIDTH + cursor_x;
        memoryVga[index] = ((uint16_t)color << 8) | (uint8_t)str[i];

        cursor_x++;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }
}
void vga_clear(void) {
    volatile uint16_t* memoryVga = (volatile uint16_t*)VGA_MEMORY;

    uint16_t blank = ((uint16_t)DARK << 8) | ' ';

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        memoryVga[i] = blank;
    }

    cursor_x = 0;
    cursor_y = 0;
}
void kprintHex(uint32_t value, enum VGA_colors color) {
    static const char hex[] = "0123456789ABCDEF";
    char buffer[11];

    buffer[0] = '0';
    buffer[1] = 'x';
    buffer[10] = '\0';

    for (int i = 0; i < 8; i++) {
        buffer[i + 2] = hex[(value >> ((7 - i) * 4)) & 0xF];
    }
    kprint(buffer, color);
}
