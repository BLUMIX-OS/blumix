
/*
 * BLUMIX Operating System
 *
 * File:        PMM.hpp
 * Description: Interface for the Physical Memory Manager (PMM),
 *              responsible for managing physical memory frames.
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

#ifndef __PMM_HPP
#define __PMM_HPP

#include <boot/boot.h>
#include <stdint.h>

/**
 * @brief Maximum storage capacity reserved for the PMM frame stack.
 *
 * Defines the stack storage size in bytes.
 */
#define PMM_STACK_SIZE 1048576

/**
 * @brief Physical memory page size in bytes.
 */
#define PAGE_SIZE 4096

#ifdef __cplusplus

#include "utils/stack/stack.hpp"

/**
 * @brief Physical Memory Manager.
 *
 * Manages physical memory frames by maintaining a stack of
 * available frame addresses.
 */
class PMM
{
      private:
	Stack<uintptr_t> stack; /**< Stack containing available physical memory frames. */

      public:
	/**
	 * @brief Constructs the Physical Memory Manager.
	 *
	 * Initializes the manager using the specified physical memory range.
	 *
	 * @param start Beginning address of the managed memory range.
	 * @param end End address of the managed memory range.
	 */
	PMM(uintptr_t start, uintptr_t end);

	/**
	 * @brief Constructs a default PMM instance.
	 */
	PMM() = default;

	/**
	 * @brief Allocates one physical memory frame.
	 *
	 * Removes an available frame from the frame stack.
	 *
	 * @return Physical address of the allocated frame.
	 */
	uintptr_t allocate_frame();

	/**
	 * @brief Releases a physical memory frame.
	 *
	 * Returns the specified frame address to the available frame stack.
	 *
	 * @param address Physical address of the frame to release.
	 */
	void free_frame(uintptr_t address);
};

#endif

#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * @brief Linker symbol marking the beginning of the kernel ELF image.
	 */
	extern char __ehdr_start[];

	/**
	 * @brief Linker symbol marking the end of the kernel image.
	 */
	extern char _end[];

	/**
	 * @brief Initializes the Physical Memory Manager.
	 *
	 * Uses the Multiboot information structure to identify available
	 * physical memory regions and prepare the frame allocator.
	 *
	 * @param mbi Pointer to the Multiboot information structure.
	 */
	void init_PMM(const multiboot_info_t *mbi);

#ifdef __cplusplus
}
/**
 * @brief Returns the global Physical Memory Manager instance.
 *
 * @return Reference to the global PMM object.
 */
PMM &getPMM();

#endif

#endif
