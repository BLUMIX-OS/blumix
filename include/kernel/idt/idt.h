
/*
 * BLUMIX Operating System
 *
 * File:        IDT.h
 * Description: Interface for initializing the Interrupt Descriptor Table (IDT).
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

#ifndef __IDT_H
#define __IDT_H

#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * @brief Initializes the Interrupt Descriptor Table (IDT).
	 *
	 * Sets up the interrupt descriptor table and loads its address
	 * into the CPU's IDTR register, allowing the processor to use
	 * the configured interrupt and exception handlers.
	 */
	void idt_init(void);

#ifdef __cplusplus
}
#endif

#endif
