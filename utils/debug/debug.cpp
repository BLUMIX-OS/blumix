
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

extern "C" const char *uint64_to_str(uint64_t value, char *buffer)
{
	char *ptr = buffer + 20;
	*ptr = '\0';

	if (value == 0)
	{
		*--ptr = '0';
		return ptr;
	}

	while (value > 0)
	{
		*--ptr = static_cast<char>('0' + (value % 10));
		value /= 10;
	}

	return ptr;
}
