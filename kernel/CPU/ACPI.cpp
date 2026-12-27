#include "kernel/CPU/CPU.h"
#include <stddef.h>
#include <stdint.h>
#include <kernel/CPU/ACPI.h>
#include <utils/structs/List.hpp>

static ACPI::RSDT *root_rsdt = nullptr;
static ACPI::XSDT *root_xsdt = nullptr;
static ACPI::MADT *madt = nullptr;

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
			auto *xsdp = reinterpret_cast<ACPI::XSDP_t *>(candidate);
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

List<CPU> ACPI::getAllCpu()
{
	List<CPU> allCpu;
	if (madt == nullptr)
	{
		return allCpu;
	}

	uint8_t *ptr = reinterpret_cast<uint8_t *>(madt) + sizeof(ACPI::MADT);
	uint8_t *end = reinterpret_cast<uint8_t *>(madt) + madt->length;

	while (ptr < end)
	{
		uint8_t entry_type = ptr[0];
		uint8_t entry_length = ptr[1];

		if (entry_length < 2 || ptr + entry_length > end)
		{
			break;
		}

		if (entry_type == 0)
		{
			if (!(entry_length >= 8))
			{
				ptr += entry_length;
				continue;
			}

			uint8_t apic_id = ptr[3];
			uint32_t flags = *reinterpret_cast<uint32_t *>(ptr + 4);
			if (!(flags & 0x3))
			{
				ptr += entry_length;
				continue;
			}

			CPU cpu;
			cpu.id = apic_id;
			allCpu.add(cpu);
		}
		ptr += entry_length;
	}

	return allCpu;
}

extern "C" void initACPI()
{
	uintptr_t ebda_start = (*(uint16_t *)0x40E) * 16;
	ACPI::RSDP_t *rsdp = scan_memory(ebda_start, ebda_start + 1024);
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
		ACPI::XSDP_t *xsdp = reinterpret_cast<ACPI::XSDP_t *>(rsdp);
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
}

extern "C" int qttCpu()
{
	return ACPI::getAllCpu().size();
}