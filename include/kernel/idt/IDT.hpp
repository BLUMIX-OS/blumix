/*
 * BLUMIX Operating System
 *
 * File:        IDT.hpp
 * Description: Definitions for the Interrupt Descriptor Table (IDT),
 *              interrupt registers and interrupt gate descriptors.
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

#ifndef __IDT_HPP
#define __IDT_HPP

#include <stdint.h>

/**
 * @brief Stores the CPU register state saved during an interrupt.
 *
 * Contains the general-purpose registers, segment register and
 * interrupt information pushed by the interrupt handling routine.
 */
struct Registers
{
	uint32_t ds;		     /**< Data segment register. */
	uint32_t edi, esi, ebp, esp; /**< General-purpose and stack registers. */
	uint32_t ebx, edx, ecx, eax; /**< General-purpose registers. */
	uint32_t int_no;	     /**< Interrupt or exception vector number. */
	uint32_t err_code;	     /**< Error code pushed by the CPU, when applicable. */
	uint32_t eip;		     /**< Instruction pointer at the time of interruption. */
	uint32_t cs;		     /**< Code segment register. */
	uint32_t eflags;	     /**< CPU flags register. */
	uint32_t useresp;	     /**< User stack pointer, when privilege changes occur. */
	uint32_t ss;		     /**< Stack segment, when privilege changes occur. */
};

/**
 * @brief Defines the format of the IDT register operand.
 *
 * Used by the LIDT instruction to load the address and size
 * of the Interrupt Descriptor Table into the CPU's IDTR register.
 */
struct IDTPointer
{
	uint16_t limit; /**< Size of the IDT in bytes minus one. */
	uint32_t base;	/**< Linear address of the IDT. */
} __attribute__((packed));

/**
 * @brief Manages the Interrupt Descriptor Table.
 *
 * Stores interrupt gate descriptors and provides operations
 * to configure and load the IDT.
 */
class IDT
{
      public:
	/**
	 * @brief Represents a single IDT entry.
	 *
	 * Defines the interrupt gate fields used by the processor
	 * to locate and execute an interrupt or exception handler.
	 */
	class Descriptor
	{
	      private:
		uint16_t offset_low;	 /**< Lower 16 bits of the handler address. */
		uint16_t selector;	 /**< Code segment selector used by the handler. */
		uint8_t zero;		 /**< Reserved field; must be zero. */
		uint8_t type_attributes; /**< Gate type, privilege level and present bit. */
		uint16_t offset_high;	 /**< Upper 16 bits of the handler address. */

	      public:
		/**
		 * @brief Constructs an empty IDT descriptor.
		 */
		Descriptor();

		/**
		 * @brief Constructs an IDT descriptor with the supplied values.
		 *
		 * @param offset Address of the interrupt handler.
		 * @param selector Code segment selector.
		 * @param type_attributes Gate type and attribute flags.
		 */
		Descriptor(uint32_t offset, uint16_t selector_, uint8_t type_attributes_);

		/**
		 * @brief Returns the complete interrupt handler address.
		 *
		 * @return The 32-bit address reconstructed from the offset fields.
		 */
		uint32_t getOffset() const;
	} __attribute__((packed));

      private:
	Descriptor descriptors[256]; /**< Array of 256 IDT descriptor pointers. */
	IDTPointer pointer;	     /**< Pointer to the IDT register structure. */

      public:
	/**
	 * @brief Constructs an IDT instance.
	 *
	 * Initializes the table and its associated IDT pointer.
	 */
	IDT();

	/**
	 * @brief Adds a descriptor to the IDT.
	 *
	 * @param Descriptor Pointer to the descriptor being added.
	 * @param i Index of the IDT entry to configure.
	 */
	void add(Descriptor Descriptor, int i);

	/**
	 * @brief Loads this IDT into the CPU.
	 *
	 * Loads the IDT address and limit into the IDTR register.
	 */
	void load();
};

/**
 * @brief Handles interrupts and exceptions received by the CPU.
 *
 * @param regs Pointer to the register state saved by the interrupt routine.
 */
extern "C" void isr_handler(const Registers *regs);

#endif
