/*
 * BLUMIX Operating System
 *
 * File:        debug.cpp
 * Description: Implements kernel debugging utilities, including
 *              character output through the Bochs/QEMU debug port
 *              (0xE9) and conversion of 64-bit unsigned integers
 *              into decimal strings.
 *
 * Copyright (C) 2026 BLUMIX-OS Contributors
 *
 * Authors:
 *   LuisOtavio13
 *
 * Maintainers:
 *   LuisOtavio13
 *   BrunoRNS
 *
 * Version:     0.0.2
 * License:     GNU General Public License v3.0 or later
 *
 * This file is part of BLUMIX.
 *
 * BLUMIX is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published
 * by the Free Software Foundation, either version 3 of the License,
 * or (at your option) any later version.
 *
 * BLUMIX is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the GNU General Public License
 * along with BLUMIX. If not, see <https://www.gnu.org/licenses/>.
 */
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
