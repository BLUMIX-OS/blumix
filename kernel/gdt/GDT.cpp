
/*
 * BLUMIX Operating System
 *
 * File:        GDT.cpp
 * Description: Implements the Global Descriptor Table (GDT),
 *              segment descriptors and Task State Segments (TSS).
 *
 *              Provides per-CPU TSS configuration, kernel stack
 *              management and GDT installation for the Bootstrap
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
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the GNU General Public License
 * along with BLUMIX. If not, see <https://www.gnu.org/licenses/>.
 */

#include <kernel/gdt/GDT.hpp>
#include <kernel/gdt/GDT.h>
#include <drivers/vga/vga.h>

alignas(16) uint8_t rawTssStacks[MAX_CPUS][16384];
GlobalDescritorTable::GlobalDescritorTable()
    : nullDescritor(0, 0, 0, 0), codeSegment(0x00000000, 0x000FFFFF, 0x9A, 0xC),
      dataSegment(0x00000000, 0x000FFFFF, 0x92, 0xC), userCodeSegment(0, 0xFFFFF, 0xFA, 0xC),
      userDataSegment(0, 0xFFFFF, 0xF2, 0xC)
{

	for (uint32_t i = 0; i < MAX_CPUS; i++)
	{
		tss_list[i] = TSS();
	}
	for (uint32_t i = 0; i < MAX_CPUS; i++)
	{
		uintptr_t bottom = reinterpret_cast<uintptr_t>(rawTssStacks[i]);
		uintptr_t top = bottom + sizeof(rawTssStacks[i]);
		tssStack[i] = Stack<uint32_t>(bottom, top);
	}

	for (uint32_t i = 0; i < MAX_CPUS; i++)
	{
		uint32_t base = reinterpret_cast<uint32_t>(&tss_list[i]);
		uint32_t limit = sizeof(TSS) - 1;

		tssSegments[i] = SegmentDescritor(base, limit, 0x89, 0x0);
	}
	GDTPointer gdtr;

	gdtr.limit = sizeof(SegmentDescritor) * (5 + MAX_CPUS) - 1;
	gdtr.base = (uint32_t)&nullDescritor;

	asm volatile("lgdt %0" : : "m"(gdtr) : "memory");
	load_segments();

	GDTPointer check;
	asm volatile("sgdt %0" : "=m"(check));

	load_tss(0);

	kprint("GDT Base: ", GREEN);
	kprintHex(check.base, GREEN);

	kprint("\nGDT Limit: ", GREEN);
	kprintHex(check.limit, GREEN);
	kprint("\n", GREEN);
}

uint32_t GlobalDescritorTable::getCurrentCpuId()
{
	uint16_t tr;
	asm volatile("str %0" : "=r"(tr));
	return (tr / sizeof(SegmentDescritor)) - 5;
}

void GlobalDescritorTable::setKernelStackForCurrentCpu(uint32_t esp0)
{
	uint32_t cpu_id = getCurrentCpuId();
	tss_list[cpu_id].setKernelStack(getDataSegment(), esp0);
}

GlobalDescritorTable::SegmentDescritor::SegmentDescritor(uint32_t base, uint32_t limit,
							 uint8_t access, uint8_t flags)
{

	// Limit: 20 bits
	limit_low = limit & 0xFFFF;

	// Base: 32 bits
	base_low = base & 0xFFFF;
	base_middle = (base >> 16) & 0xFF;
	base_high = (base >> 24) & 0xFF;

	// Access Byte
	access_byte = access;

	limit_flags = ((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4);
}
GlobalDescritorTable::~GlobalDescritorTable()
{
}

uint16_t GlobalDescritorTable::getCodeSegment()
{
	return (uint16_t)0x08;
}

uint16_t GlobalDescritorTable::getDataSegment()
{
	return (uint16_t)0x10;
}

GlobalDescritorTable &get_gdt()
{
	static GlobalDescritorTable gdt;
	return gdt;
}

void GlobalDescritorTable::load_tss(uint32_t cpu_id)
{
	uint32_t kernel_esp = tssStack[cpu_id].getTop();
	tss_list[cpu_id].setKernelStack(getDataSegment(), kernel_esp);

	uint16_t tss_selector = (5 + cpu_id) * sizeof(SegmentDescritor);
	asm volatile("ltr %0" : : "r"(tss_selector));
}

void GlobalDescritorTable::install_for_ap(uint32_t cpu_id)
{
	GDTPointer gdtr;
	gdtr.limit = sizeof(SegmentDescritor) * (5 + MAX_CPUS) - 1;
	gdtr.base = (uint32_t)&nullDescritor;
	asm volatile("lgdt %0" : : "m"(gdtr) : "memory");
	load_segments();
	load_tss(cpu_id);
}

extern "C" void gdt_init_ap(uint32_t cpuid)
{
	get_gdt().install_for_ap(cpuid);
}

void gdt_init(void)
{
	(void)get_gdt();
}