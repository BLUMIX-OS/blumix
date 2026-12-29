
/*
 * BLUMIX Operating System
 *
 * File:        CPU.h
 * Description: Defines CPU identification structures and interfaces
 *              for multiprocessor initialization and AP startup.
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

#ifndef CPU__H
#define CPU__H

#include <stdint.h>

/*
 * Represents a processor discovered through ACPI.
 *
 * Stores the processor identifier provided by ACPI
 * and its corresponding Local APIC identifier.
 */
struct CPU
{
	// Processor identifier assigned by ACPI.
	uint32_t ACPIProcessorID;

	// Local APIC identifier used to address the processor.
	uint32_t APICID;
};

/*
 * Mailbox structure used to transfer startup information
 * from the Bootstrap Processor (BSP) to an Application
 * Processor (AP).
 *
 * Contains the initial stack address, startup entry point
 * and processor identifier.
 *
 * Packed to preserve the expected memory layout.
 */
struct ApMailbox
{
	// Initial stack address assigned to the AP.
	uint32_t stack;

	// Address of the AP startup entry function.
	uint32_t entry;

	// Identifier of the processor being initialized.
	uint32_t cpuid;
} __attribute__((packed));

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

	/*
	 * Application Processor startup entry point.
	 *
	 * Called by an AP after executing the startup trampoline.
	 *
	 * Parameters:
	 *   cpuid - Identifier of the processor being initialized.
	 */
	void ap_entry(uint32_t cpuid);

	/**
	 * @brief Handles execution on the bootstrap or application CPU.
	 */
	void mainCpu(uint32_t cpuid);

	/*
	 * Initializes the available Application Processors.
	 *
	 * Discovers the processors and initiates their startup
	 * procedure through the Local APIC.
	 */
	void initAllCpu();

#ifdef __cplusplus
}
#endif // __cplusplus

/*
 * Starts an individual Application Processor.
 *
 * Prepares the processor startup information and initiates
 * its execution through the AP startup mechanism.
 *
 * Parameters:
 *   cpuid     - Identifier of the target processor.
 *   stack_top - Top address of the stack assigned to the AP.
 */
void start_single_ap(uint32_t cpuid, uint32_t stack_top);

#endif // CPU__H
