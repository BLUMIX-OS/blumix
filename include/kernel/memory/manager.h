
/*
 * BLUMIX Operating System
 *
 * File:        manager.h
 * Description: Public interface for kernel heap memory allocation
 *              and deallocation.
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

#ifndef MANAGER__H
#define MANAGER__H

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Allocates memory from the kernel heap.
 *
 * Requests a memory block with the specified size.
 *
 * @param size Number of bytes to allocate.
 * @return Pointer to the allocated memory block, or NULL if allocation fails.
 */
void *kmalloc(size_t size);

/**
 * @brief Releases a previously allocated memory block.
 *
 * Returns the memory block to the kernel heap allocator.
 *
 * @param ptr Pointer to the memory block to release.
 */
void kfree(void *ptr);

/**
 * @brief Initializes the kernel heap allocator.
 *
 * Prepares the heap management structures before dynamic
 * memory allocation is performed.
 */
#ifdef __cplusplus
extern "C"
{
#endif
	void kmalloc_init();
#ifdef __cplusplus
}
#endif

#endif // MANAGER__H
