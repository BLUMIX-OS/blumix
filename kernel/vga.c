
#include "kernel/vga.h"
static int cursor_x = 0;
static int cursor_y = 0;
void kprint(const char *str, enum VGA_colors color)
{
    volatile uint16_t *memoryVga = (volatile uint16_t *)VGA_MEMORY;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '\n')
        {
            cursor_x = 0;
            cursor_y++;
            continue;
        }

        int index = cursor_y * VGA_WIDTH + cursor_x;
        memoryVga[index] = ((uint16_t)color << 8) | (uint8_t)str[i];

        cursor_x++;
        if (cursor_x >= VGA_WIDTH)
        {
            cursor_x = 0;
            cursor_y++;
        }
    }
}
