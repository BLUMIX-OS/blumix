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
#include <stddef.h>
#include <stdint.h>
#include <memory.h>

extern "C" void *memset(void *dest, int val, size_t len);

extern "C" void *memcpy(void *dest, const void *src, size_t n)
{
	auto *d = static_cast<uint8_t *>(dest);
	const auto *s = static_cast<const uint8_t *>(src);

	constexpr size_t kWordSize = sizeof(uint32_t);
	constexpr uintptr_t kAlignMask = kWordSize - 1;

	auto is_aligned = [kAlignMask](const void *ptr) -> bool
	{ return (reinterpret_cast<uintptr_t>(ptr) & kAlignMask) == 0; };
	if (n >= kWordSize)
	{
		while (!is_aligned(d))
		{
			*d++ = *s++;
			n--;
		}

		if (is_aligned(s))
		{
			auto *d32 = reinterpret_cast<uint32_t *>(d);
			const auto *s32 = reinterpret_cast<const uint32_t *>(s);

			while (n >= kWordSize * 4)
			{
				d32[0] = s32[0];
				d32[1] = s32[1];
				d32[2] = s32[2];
				d32[3] = s32[3];
				d32 += 4;
				s32 += 4;
				n -= kWordSize * 4;
			}

			while (n >= kWordSize)
			{
				*d32++ = *s32++;
				n -= kWordSize;
			}

			d = reinterpret_cast<uint8_t *>(d32);
			s = reinterpret_cast<const uint8_t *>(s32);
		}
	}

	while (n > 0)
	{
		*d++ = *s++;
		n--;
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
