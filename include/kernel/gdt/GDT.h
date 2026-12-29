
/*
 * BLUMIX Operating System
 *
 * File:        GDT.h
 * Description: Declares the Global Descriptor Table (GDT)
 *              initialization interfaces for the Bootstrap
 *              Processor (BSP) and Application Processors (APs).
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

#ifndef GDT_H
#define GDT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

	/*
	 * Initializes the Global Descriptor Table (GDT)
	 * for the Bootstrap Processor (BSP).
	 *
	 * Sets up the kernel segment descriptors and
	 * loads the GDT into the processor.
	 */
	void gdt_init(void);

	/*
	 * Initializes the GDT and Task State Segment (TSS)
	 * configuration for an Application Processor (AP).
	 *
	 * Parameters:
	 *   cpuid - Identifier of the processor being initialized.
	 */
	void gdt_init_ap(uint32_t cpuid);

#ifdef __cplusplus
}
#endif

#endif
