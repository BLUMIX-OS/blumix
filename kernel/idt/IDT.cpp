
/*
 * BLUMIX Operating System
 *
 * File:        IDT.cpp
 * Description: Implements the Interrupt Descriptor Table (IDT)
 *              and interrupt gate descriptor management.
 *
 *              Provides IDT initialization, exception handler
 *              registration and CPU exception handling, including
 *              diagnostic information for processor faults.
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
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the GNU General Public License
 * along with BLUMIX. If not, see <https://www.gnu.org/licenses/>.
 */

#include <kernel/idt/IDT.hpp>
#include <drivers/vga/vga.h>
#include <kernel/idt/idt.h>
#include <utils/debug/debug.h>

#include <stdint.h>

static IDT kernel_idt;

IDT::Descriptor::Descriptor()
{
	this->offset_low = 0;
	this->selector = 0;
	this->zero = 0;
	this->type_attributes = 0;
	this->offset_high = 0;
}
IDT::IDT() : pointer{0, 0}
{
	for (int i = 0; i < 256; i++)
	{
		descriptors[i] = Descriptor();
	}
}
IDT::Descriptor::Descriptor(uint32_t offset, uint16_t selector_, uint8_t type_attributes_)
{
	this->offset_low = offset & 0xFFFF;
	this->selector = selector_;
	this->zero = 0;
	this->type_attributes = type_attributes_;
	this->offset_high = (offset >> 16) & 0xFFFF;
}

uint32_t IDT::Descriptor::getOffset() const
{
	return ((uint32_t)this->offset_high << 16) | this->offset_low;
}

void IDT::add(Descriptor descriptor, int i)
{
	if (i >= 0 && i < 256)
	{
		this->descriptors[i] = descriptor;
	}
}
extern "C" uint32_t isr_stub_table[];
void IDT::load()
{
	this->pointer.limit = (sizeof(Descriptor) * 256) - 1;
	this->pointer.base = (uint32_t)&this->descriptors[0];

	for (int i = 0; i < 32; i++)
	{
		this->add(IDT::Descriptor(isr_stub_table[i], 0x08, 0x8E), i);
	}

	asm volatile("lidt (%0)" : : "r"(&this->pointer) : "memory");
}

extern "C" void isr_handler(const Registers *regs)
{
	uint32_t vector = regs->int_no;

	kprint("Exception vector: ", RED);
	kprintHex(vector, RED);

	kprint("Error Code: ", RED);
	kprintHex(regs->err_code, RED);

	switch (vector)
	{
	case 0:
		kprint("Divide Error\n", RED);
		debug("Divide Error\n");
		break;
	case 8:
		kprint("Double Fault\n", RED);
		debug("Double Fault\n");
		break;
	case 10:
		kprint("Invalid TSS\n", RED);
		debug("Invalid TSS\n");
		break;
	case 11:
		kprint("Segment Not Present\n", RED);
		debug("Segment Not Present\n");
		break;
	case 12:
		kprint("Stack-Segment Fault\n", RED);
		debug("Stack-Segment Fault\n");
		break;
	case 13:
		kprint("General Protection\n", RED);
		debug("General Protection\n");
		break;
	case 14:
	{
		uint32_t fault_address;

		asm volatile("mov %%cr2, %0" : "=r"(fault_address));

		kprint("Page Fault!\n", RED);
		debug("Page Fault!\n");

		kprintHex(fault_address, RED);
		break;
	}

	case 17:
		kprint("Alignment Check\n", RED);
		debug("Alignment Check\n");
		break;
	case 21:
		kprint("Control Protection Exception\n", RED);
		debug("Control Protection Exception\n");
		break;
	default:
		kprint("Unhandled exception!\n", RED);
		debug("Unhandled exception!\n");
		break;
	}

	asm volatile("cli");
	for (;;)
	{
		asm volatile("hlt");
	}
}

extern "C" void idt_init()
{
	kernel_idt.load();
	kprint("IDT successfully loaded!\n", GREEN);
}
