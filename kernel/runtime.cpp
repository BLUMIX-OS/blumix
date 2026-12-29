/*
 * BLUMIX Operating System
 *
 * File:        runtime.cpp
 * Description: Implements fundamental memory manipulation routines,
 *              including memcpy() for copying memory regions and
 *              memset() for filling memory regions with a specified value.
 *
 * Copyright (C) 2026 BLUMIX-OS Contributors
 *
 * Authors:
 *   LuisOtavio13
 *
 * Maintainers:
 *   LuisOtavio13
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
#include <stddef.h>
#include <stdint.h>
#include <memory.h>

extern "C" void *memset(void *dest, int val, size_t len);

extern "C" void *memcpy(void *dest, const void *src, size_t n)
{
	uint8_t *d = static_cast<uint8_t *>(dest);
	const uint8_t *s = static_cast<const uint8_t *>(src);
	for (size_t i = 0; i < n; i++)
	{
		d[i] = s[i];
	}
	return dest;
}

extern "C" void *memset(void *dest, int val, size_t len)
{
	uint8_t *ptr = reinterpret_cast<uint8_t *>(dest);
	while (len-- > 0)
	{
		*ptr++ = (uint8_t)val;
	}
	return dest;
}
