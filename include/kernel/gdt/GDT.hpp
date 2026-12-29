
/*
 * BLUMIX Operating System
 *
 * File:        GDT.hpp
 * Description: Defines the Global Descriptor Table (GDT),
 *              segment descriptors and per-CPU Task State
 *              Segment (TSS) management for x86 processors.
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

#ifndef __GDT_HPP
#define __GDT_HPP

#include <stdint.h>
#include <arch/i386/segments/TSS.hpp>
#include <utils/stack/stack.hpp>

/*
 * Maximum number of processors supported by the
 * per-CPU GDT and TSS management structures.
 */
#define MAX_CPUS 32

/*
 * Loads the kernel segment registers using the
 * currently configured GDT.
 */
extern "C" void load_segments();

/*
 * Defines the pointer structure passed to the LGDT
 * instruction.
 *
 * Contains the GDT size limit and its base address.
 */
struct GDTPointer
{
	// Size of the GDT in bytes, minus one.
	uint16_t limit;

	// Base address of the GDT.
	uint32_t base;
} __attribute__((packed));

/*
 * Manages the Global Descriptor Table (GDT).
 *
 * Provides kernel and user segment descriptors,
 * per-CPU Task State Segments and kernel stack
 * configuration for interrupt handling.
 */
class GlobalDescritorTable
{
      public:
	/*
	 * Represents an individual GDT segment descriptor.
	 *
	 * Stores the segment base address, limit,
	 * access permissions and descriptor flags.
	 */
	class SegmentDescritor
	{
	      private:
		// Bits 0-15 of the segment limit.
		uint16_t limit_low = 0;

		// Bits 0-15 of the segment base address.
		uint16_t base_low = 0;

		// Bits 16-23 of the segment base address.
		uint8_t base_middle = 0;

		// Access permissions and descriptor type.
		uint8_t access_byte = 0;

		// Upper limit bits and descriptor flags.
		uint8_t limit_flags = 0;

		// Bits 24-31 of the segment base address.
		uint8_t base_high = 0;

	      public:
		/*
		 * Creates an empty segment descriptor.
		 */
		SegmentDescritor() = default;

		/*
		 * Creates a segment descriptor with the
		 * specified base, limit, access byte and flags.
		 *
		 * Parameters:
		 *   base   - Segment base address.
		 *   limit  - Segment size limit.
		 *   access - Access permissions and descriptor type.
		 *   flags  - Granularity and operand-size flags.
		 */
		SegmentDescritor(uint32_t base, uint32_t limit, uint8_t access, uint8_t flags);

		/*
		 * Retrieves the reconstructed 32-bit segment
		 * base address.
		 *
		 * Returns:
		 *   Segment base address.
		 */
		uint32_t getBase();

		/*
		 * Retrieves the reconstructed segment limit.
		 *
		 * Returns:
		 *   Segment limit.
		 */
		uint32_t getLimit();

	} __attribute__((packed));

      public:
	/*
	 * Constructs and initializes the Global Descriptor Table,
	 * including the kernel, user and per-CPU TSS descriptors.
	 */
	GlobalDescritorTable();

	/*
	 * Releases resources associated with the GDT object.
	 */
	~GlobalDescritorTable();

	// Null descriptor, reserved as the first GDT entry.
	SegmentDescritor nullDescritor;

	// Kernel code segment descriptor.
	SegmentDescritor codeSegment;

	// Kernel data segment descriptor.
	SegmentDescritor dataSegment;

	// User-mode code segment descriptor.
	SegmentDescritor userCodeSegment;

	// User-mode data segment descriptor.
	SegmentDescritor userDataSegment;

	// TSS descriptors assigned to individual processors.
	SegmentDescritor tssSegments[MAX_CPUS];

	// Task State Segment instances assigned to each processor.
	TSS tss_list[MAX_CPUS];

	// Stacks used for per-CPU TSS management.
	Stack<uint32_t> tssStack[MAX_CPUS];

	/*
	 * Returns the GDT selector for the kernel code segment.
	 *
	 * Returns:
	 *   Kernel code segment selector.
	 */
	static uint16_t getCodeSegment();

	/*
	 * Returns the GDT selector for the kernel data segment.
	 *
	 * Returns:
	 *   Kernel data segment selector.
	 */
	static uint16_t getDataSegment();

	/*
	 * Installs the GDT and TSS configuration for an
	 * Application Processor.
	 *
	 * Parameters:
	 *   cpu_id - Identifier of the target processor.
	 */
	void install_for_ap(uint32_t cpu_id);

	/*
	 * Loads the Task Register (TR) with the TSS selector
	 * associated with the specified processor.
	 *
	 * Parameters:
	 *   cpu_id - Identifier of the processor.
	 */
	void load_tss(uint32_t cpu_id);

	/*
	 * Determines the identifier of the currently executing
	 * processor using its loaded Task State Segment.
	 *
	 * Returns:
	 *   Current processor identifier.
	 */
	static uint32_t getCurrentCpuId();

	/*
	 * Updates the kernel stack pointer (ESP0) in the
	 * current processor's TSS.
	 *
	 * Parameters:
	 *   esp0 - New kernel stack top address.
	 */
	void setKernelStackForCurrentCpu(uint32_t esp0);

	/*
	 * Retrieves the GDT selector associated with a
	 * specific TSS entry.
	 *
	 * Parameters:
	 *   index - Index of the TSS entry.
	 *
	 * Returns:
	 *   TSS segment selector.
	 */
	static uint16_t getTSSSegment(uint32_t index);
};

/*
 * Provides access to the global GDT manager instance.
 *
 * Returns:
 *   Reference to the GlobalDescritorTable instance.
 */
GlobalDescritorTable &get_gdt();

#endif
