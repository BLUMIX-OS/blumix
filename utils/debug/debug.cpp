
#include "utils/debug/debug.h"
#include <kernel/ports/Ports.hpp>
#include <stddef.h>

extern "C" void debug(const char *str)
{
	Port8Bit debug_serial_port((uint8_t)0xE9);
	for (size_t i = 0; str[i] != '\0'; i++)
	{
		debug_serial_port.Write(str[i]);
	}
}