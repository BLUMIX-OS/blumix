#ifndef DRIVERS_VGA_H
#define DRIVERS_VGA_H

#include <stdint.h>

#define VGA_MEMORY 0xB8000 // VGA VRAM memory address for writing in color text mode
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

enum VGA_colors {
    DARK = 0x00,
    BLUE = 0x01,
    GREEN = 0x02,
    CYAN = 0x03,
    RED = 0x04,
    MAGENTA = 0x05,
    BROWN = 0x06,
    LIGHT_GRAY = 0x07,
    DARK_GRAY = 0x08,
    LIGHT_BLUE = 0x09,
    LIGHT_GREEN = 0x0A,
    LIGHT_CYAN = 0x0B,
    LIGHT_RED = 0x0C,
    LIGHT_MAGENTA = 0x0D,
    YELLOW = 0x0E,
    WHITE = 0x0F
};
#ifdef __cplusplus
extern "C" {
#endif

void kprint(const char* str, enum VGA_colors color);
void vga_clear(void);
void kprintHex(uint32_t value, enum VGA_colors color);

#ifdef __cplusplus
}
#endif

#endif
