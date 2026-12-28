#include "kernel/CPU/ACPI.h"
#include <i386/memory/VMM.h>
#include "utils/structs/List.hpp"
#include <stddef.h>
#include <stdint.h>
#include <kernel/CPU/CPU.h>
#include <kernel/clock/Time.h>
#include <utils/debug/debug.h>
#define MAX_CPUS 32
constexpr size_t STACK_SIZE = 8192;
alignas(16) static uint8_t ap_stacks[MAX_CPUS][STACK_SIZE];

extern "C"
{
	extern uint8_t ap_trampoline_start[];
	extern uint8_t ap_trampoline_data[];
	extern uint8_t ap_trampoline_end[];
};

static void copy(void *dest, const void *src, size_t n)
{
	uint8_t *d = (uint8_t *)dest;
	const uint8_t *s = (const uint8_t *)src;

	for (size_t i = 0; i < n; i++)
	{
		d[i] = s[i];
	}
}

static uint32_t get_current_lapic_id()
{
	uint32_t ebx;
	asm volatile("cpuid" : "=b"(ebx) : "a"(1) : "ecx", "edx");
	return (ebx >> 24) & 0xFF;
}

extern "C" void mainCpu(uint32_t cpuid)
{
	char buffer[21];
    debug("CPU: ");
	debug(uint64_to_str(cpuid, buffer));
    debug("\n");
	while (true)
	{
		asm volatile("hlt");
	}
}
void start_single_ap(uint32_t cpuid, uint32_t stack_top)
{
	uintptr_t dest_addr = 0x8000;

	size_t size = reinterpret_cast<uintptr_t>(ap_trampoline_end) -
		      reinterpret_cast<uintptr_t>(ap_trampoline_start);

	copy((void *)dest_addr, ap_trampoline_start, size);

	uintptr_t data_offset = reinterpret_cast<uintptr_t>(ap_trampoline_data) -
				reinterpret_cast<uintptr_t>(ap_trampoline_start);

	ApMailbox *data = (ApMailbox *)(dest_addr + data_offset);

	data->stack = stack_top;
	data->entry = (uint32_t)(uintptr_t)mainCpu;
	data->cpuid = cpuid;

	volatile uint32_t *lapic = (volatile uint32_t *)ACPI::getLocalApicAddress();
    lapic[0xF0 / 4] |= 0x1FF;
    
	lapic[0x310 / 4] = (cpuid << 24);
	lapic[0x300 / 4] = 0x00004500;
	while (lapic[0x300 / 4] & (1 << 12));
	Time::sleep_ms(10);

	lapic[0x310 / 4] = (cpuid << 24);
	lapic[0x300 / 4] = 0x00004608;
	while (lapic[0x300 / 4] & (1 << 12))
		;
	Time::sleep_us(200);

	lapic[0x310 / 4] = (cpuid << 24);
	lapic[0x300 / 4] = 0x00004608;
	while (lapic[0x300 / 4] & (1 << 12))
		;
	Time::sleep_us(200);
}

extern "C" void initAllCpu()
{
	List<CPU> allCpu = ACPI::getAllCpu();
    uintptr_t lapic_phys = static_cast<uintptr_t>(ACPI::getLocalApicAddress());
    getVMM().map(lapic_phys & ~0xFFF, lapic_phys & ~0xFFF, 0x1B);

	for (size_t i = 0; i < allCpu.size(); i++)
	{
		if (allCpu[i].APICID == get_current_lapic_id())
		{
			continue;
		}
		uint32_t stack_top = reinterpret_cast<uint32_t>(ap_stacks[i]) + STACK_SIZE;
		start_single_ap(allCpu[i].APICID, stack_top);
	}
}