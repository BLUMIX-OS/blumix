/*
 * BLUMIX Operating System
 *
 * File:        boot.h
 * Description: Defines Multiboot boot information structures.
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
#ifndef KERNEL_BOOT_H
#define KERNEL_BOOT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif
	/*
	 * Stores boot information provided by the Multiboot-compliant
	 * bootloader to the kernel.
	 *
	 * Includes memory information, boot device, command-line data,
	 * memory map location, module information and framebuffer details.
	 *
	 * All fields follow the Multiboot structure layout.
	 */
	typedef struct
	{
		uint32_t flags;
		uint32_t mem_lower;
		uint32_t mem_upper;
		uint32_t boot_device;
		uint32_t cmdline;
		uint32_t mods_count;
		uint32_t mods_addr;
		uint32_t syms[4];
		uint32_t mmap_length;
		uint32_t mmap_addr;
		uint32_t drives_length;
		uint32_t drives_addr;
		uint32_t config_table;
		uint32_t boot_loader_name;
		uint32_t apm_table;
		uint32_t vbe_control_info;
		uint32_t vbe_mode_info;
		uint16_t vbe_mode;
		uint16_t vbe_interface_seg;
		uint16_t vbe_interface_off;
		uint16_t vbe_interface_len;

		uint64_t framebuffer_addr;
		uint32_t framebuffer_pitch;
		uint32_t framebuffer_width;
		uint32_t framebuffer_height;
		uint8_t framebuffer_bpp;
		uint8_t framebuffer_type;
		uint8_t color_info[6];
	} __attribute__((packed)) multiboot_info_t;

	/*
	 * Represents an entry in the Multiboot memory map.
	 *
	 * Describes a physical memory region through its base address,
	 * length and type. The type identifies whether the region is
	 * available RAM or reserved memory.
	 *
	 * The size field specifies the size of the remaining entry data.
	 */
	typedef struct
	{
		uint32_t size;
		uint64_t addr;
		uint64_t len;
		uint32_t type;
	} __attribute__((packed)) multiboot_mmap_entry_t;

#ifdef __cplusplus
}
#endif

#endif // KERNEL_BOOT_H
