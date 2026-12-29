
/*
 * BLUMIX Operating System
 *
 * File:       ACPI.cpp
 * Description: Implements ACPI table discovery, parsing and
 *              processor information retrieval.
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
 * Version:    0.0.2
 * License:    GNU General Public License v3.0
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

#include <memory.h>
#include <kernel/CPU/CPU.h>
#include <stddef.h>
#include <stdint.h>
#include <kernel/CPU/ACPI.h>
#include <utils/structs/List.hpp>
#include <utils/debug/debug.h>

static ACPI::RSDT *root_rsdt = nullptr;
static ACPI::XSDT *root_xsdt = nullptr;
static ACPI::MADT *madt = nullptr;
static ACPI::FADT *fadt = nullptr;
static uint32_t tsc_khz = 0;
static inline uint32_t inl(uint16_t port)
{
	uint32_t ret;
	__asm__ __volatile__("inl %1, %0" : "=a"(ret) : "Nd"(port));
	return ret;
}

static inline uint64_t read_tsc()
{
	uint32_t lo;
	uint32_t hi;
	__asm__ __volatile__("lfence; rdtsc" : "=a"(lo), "=d"(hi));
	return ((uint64_t)hi << 32) | lo;
}

bool ACPI::verify_checksum(const void *data, uint32_t length)
{
	const uint8_t *ptr = static_cast<const uint8_t *>(data);

	uint8_t sum = 0;

	for (uint32_t i = 0; i < length; i++)
	{
		sum += ptr[i];
	}

	return sum == 0;
}
static bool mem_equal(const char *a, const char *b, int len)
{
	for (int i = 0; i < len; i++)
	{
		if (a[i] != b[i])
		{
			return false;
		}
	}
	return true;
}

static ACPI::RSDP_t *scan_memory(uintptr_t start, uintptr_t end)
{
	for (uintptr_t addr = start; addr <= end - 20; addr += 16)
	{

		ACPI::RSDP_t *candidate = reinterpret_cast<ACPI::RSDP_t *>(addr);
		if (!mem_equal(candidate->signature, "RSD PTR ", 8))
		{
			continue;
		}
		if (!ACPI::verify_checksum(candidate, 20))
		{
			continue;
		}
		if (candidate->revision >= 2)
		{
			if (addr + 36 > end)
			{
				continue;
			}
			const auto *xsdp = reinterpret_cast<const ACPI::XSDP_t *>(candidate);
			if (xsdp->length < 36 || addr + xsdp->length > end)
			{
				continue;
			}
			if (!ACPI::verify_checksum(xsdp, xsdp->length))
			{
				continue;
			}
		}
		return candidate;
	}
	return nullptr;
}

static void search_madt()
{
	ACPI::SDT_header *madtLocal = ACPI::findTable("APIC");
	madt = reinterpret_cast<ACPI::MADT *>(madtLocal);
}

ACPI::SDT_header *ACPI::findTable(const char *signature)
{

	if (root_rsdt == nullptr && root_xsdt == nullptr)
	{
		return nullptr;
	}

	uint8_t ptr_size = (root_xsdt != nullptr) ? 8 : 4;
	uint32_t size =
		(root_xsdt != nullptr) ? root_xsdt->header.length : root_rsdt->header.length;

	uint32_t count = (size - sizeof(SDT_header)) / ptr_size;

	for (size_t i = 0; i < count; i++)
	{
		uintptr_t addr = (root_xsdt != nullptr)
					 ? static_cast<uintptr_t>(root_xsdt->entries[i])
					 : static_cast<uintptr_t>(root_rsdt->entries[i]);

		SDT_header *entry = reinterpret_cast<SDT_header *>(addr);

		if (entry->length < sizeof(SDT_header))
		{
			continue;
		}
		if (mem_equal(entry->signature, signature, 4) &&
		    verify_checksum(entry, entry->length))
		{
			return entry;
		}
	}

	return nullptr;
}

static bool find_cpu(const List<CPU> &list, uint32_t apic_id)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		if (list[i].APICID == apic_id)
		{
			return false;
		}
	}
	return true;
}

static bool parseLocalApic(const uint8_t *ptr, uint8_t length, CPU &outCpu)
{
	if (length < 8)
	{
		return false;
	}

	uint32_t flags = 0;
	memcpy(&flags, ptr + 4, sizeof(flags));
	if ((flags & 0x3) == 0U)
	{
		return false;
	}

	outCpu.ACPIProcessorID = ptr[2];
	outCpu.APICID = ptr[3];
	return true;
}

static bool parseLocalX2Apic(const uint8_t *ptr, uint8_t length, CPU &outCpu)
{
	if (length < 16)
	{
		return false;
	}

	uint32_t flags = 0;
	memcpy(&flags, ptr + 8, sizeof(flags));
	if ((flags & 0x3) == 0U)
	{
		return false;
	}

	memcpy(&outCpu.APICID, ptr + 4, sizeof(uint32_t));
	memcpy(&outCpu.ACPIProcessorID, ptr + 12, sizeof(uint32_t));
	return true;
}

static void addCpuIfUnique(List<CPU> &cpuList, const CPU &cpu)
{
	if (find_cpu(cpuList, cpu.APICID))
	{
		cpuList.add(cpu);
	}
}

static void debugPrintCpus(const List<CPU> &cpuList)
{
	char buffer[21];
	for (size_t i = 0; i < cpuList.size(); i++)
	{
		const char *apic_str = uint64_to_str(cpuList[i].APICID, buffer);
		debug(apic_str);
	}
}

List<CPU> ACPI::getAllCpu()
{
	List<CPU> allCpu;
	if (madt == nullptr)
	{
		return allCpu;
	}

	const uint8_t *ptr = reinterpret_cast<const uint8_t *>(madt) + sizeof(ACPI::MADT);
	const uint8_t *end = reinterpret_cast<const uint8_t *>(madt) + madt->length;

	while (ptr < end)
	{
		uint8_t entry_type = ptr[0];
		uint8_t entry_length = ptr[1];

		if (entry_length < 2 || ptr + entry_length > end)
		{
			break;
		}

		CPU cpu;
		bool valid = false;

		if (entry_type == 0)
		{
			valid = parseLocalApic(ptr, entry_length, cpu);
		}
		else if (entry_type == 9)
		{
			valid = parseLocalX2Apic(ptr, entry_length, cpu);
		}

		if (valid)
		{
			addCpuIfUnique(allCpu, cpu);
		}

		ptr += entry_length;
	}

	debugPrintCpus(allCpu);
	return allCpu;
}

static void search_fadt()
{
	ACPI::SDT_header *header = ACPI::findTable("FACP");
	fadt = reinterpret_cast<ACPI::FADT *>(header);
}

extern "C" void initACPI()
{
	volatile uintptr_t ebda_ptr_addr = 0x40E;
	uintptr_t ebda_start = (*reinterpret_cast<uint16_t *>(ebda_ptr_addr)) * 16;
	const ACPI::RSDP_t *rsdp = scan_memory(ebda_start, ebda_start + 1024);
	if (rsdp == nullptr)
	{
		rsdp = scan_memory((uintptr_t)0x000E0000, (uintptr_t)0x00100000);
	}

	if (rsdp == nullptr)
	{
		return;
	}

	if (rsdp->revision >= 2)
	{
		const ACPI::XSDP_t *xsdp = reinterpret_cast<const ACPI::XSDP_t *>(rsdp);
		if (ACPI::verify_checksum(xsdp, xsdp->length))
		{
			auto *xsdt = reinterpret_cast<ACPI::XSDT *>(
				static_cast<uintptr_t>(xsdp->xsdpAdress));

			if (xsdt->header.length >= sizeof(ACPI::SDT_header) &&
			    mem_equal(xsdt->header.signature, "XSDT", 4) &&
			    ACPI::verify_checksum(xsdt, xsdt->header.length))
			{
				root_xsdt = xsdt;
			}
		}
	}

	if (root_xsdt == nullptr && rsdp->rsdtAdress != 0)
	{
		auto *rsdt =
			reinterpret_cast<ACPI::RSDT *>(static_cast<uintptr_t>(rsdp->rsdtAdress));
		if (rsdt->header.length >= sizeof(ACPI::SDT_header) &&
		    mem_equal(rsdt->header.signature, "RSDT", 4) &&
		    ACPI::verify_checksum(rsdt, rsdt->header.length))
		{
			root_rsdt = rsdt;
		}
	}

	search_madt();
	search_fadt();
}

uint32_t ACPI::calibrateTSCKhz()
{
	if (fadt == nullptr || (fadt->PMTimerBlock == 0 && fadt->X_PMTimerBlock.Address == 0))
	{
		return 0;
	}

	bool is_32bit = (fadt->Flags & (1 << 8)) != 0;
	uint32_t mask = is_32bit ? 0xFFFFFFFF : 0x00FFFFFF;

	uint32_t target_ticks = ACPI_PM_TIMER_FREQ / 100;

	uint32_t start_pm = readPMTimer() & mask;
	uint64_t start_tsc = read_tsc();

	while (true)
	{
		uint32_t now_pm = readPMTimer() & mask;
		uint32_t elapsed_pm = (now_pm - start_pm) & mask;
		if (elapsed_pm >= target_ticks)
		{
			break;
		}
	}

	uint64_t end_tsc = read_tsc();
	uint64_t delta_tsc = end_tsc - start_tsc;
	tsc_khz = static_cast<uint32_t>(delta_tsc / 10);
	return tsc_khz;
}

uint32_t ACPI::readPMTimer()
{
	if (fadt == nullptr)
	{
		return 0;
	}
	if (fadt->length >= 244 && fadt->X_PMTimerBlock.Address != 0)
	{
		if (fadt->X_PMTimerBlock.AddressSpace == 1)
		{
			return inl(static_cast<uint16_t>(fadt->X_PMTimerBlock.Address));
		}
		if (fadt->X_PMTimerBlock.AddressSpace == 0)
		{
			return *reinterpret_cast<uint32_t *>(
				static_cast<uintptr_t>(fadt->X_PMTimerBlock.Address));
		}
	}

	if (fadt->PMTimerBlock != 0)
	{
		return inl(static_cast<uint16_t>(fadt->PMTimerBlock));
	}
	return 0;
}

void ACPI::sleep_ms(uint32_t ms)
{
	uint64_t ticks = static_cast<uint64_t>(tsc_khz) * ms;
	uint64_t start = read_tsc();
	while ((read_tsc() - start) < ticks)
	{
		__asm__ __volatile__("pause");
	}
}

void ACPI::sleep_us(uint32_t us)
{
	uint64_t ticks = (static_cast<uint64_t>(tsc_khz) * us) >> 10;
	uint64_t start = read_tsc();
	while ((read_tsc() - start) < ticks)
	{
		__asm__ __volatile__("pause");
	}
}
uint64_t ACPI::getLocalApicAddress()
{
	if (madt == nullptr)
	{
		return 0;
	}

	uint64_t lapic_addr = madt->localApicAddr;

	uint8_t *ptr = reinterpret_cast<uint8_t *>(madt) + sizeof(ACPI::MADT);
	const uint8_t *end = reinterpret_cast<const uint8_t *>(madt) + madt->length;

	while (ptr < end)
	{
		uint8_t entry_type = ptr[0];
		uint8_t entry_length = ptr[1];

		if (entry_length < 2 || ptr + entry_length > end)
		{
			break;
		}

		if (entry_type == 5 && entry_length >= 12)
		{
			lapic_addr = *reinterpret_cast<uint64_t *>(ptr + 4);
			break;
		}

		ptr += entry_length;
	}

	return lapic_addr;
}

bool ACPI::isPMTimer32Bit()
{
	if (fadt == nullptr)
	{
		debug("Fadt is null");
		return false;
	}
	return (fadt->Flags & (1 << 8)) != 0;
}

extern "C" int qttCpu()
{
	return static_cast<int>(ACPI::getAllCpu().size());
}