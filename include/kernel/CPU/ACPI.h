#ifndef ACPI__H
#define ACPI__H

#ifdef __cplusplus

#include <stdint.h>
#include <kernel/CPU/CPU.h>
#include <utils/structs/List.hpp>

namespace ACPI
{

struct SDT_header
{
	char signature[4];
	uint32_t length;
	uint8_t revision;
	uint8_t checksum;
	char oemid[6];
	char oemTableId[8];
	uint32_t oemRevision;
	uint32_t creatorID;
	uint32_t creatorRevision;
} __attribute__((packed));

struct RSDP_t
{
	char signature[8];
	uint8_t checksum;
	char oemid[6];
	uint8_t revision;
	uint32_t rsdtAdress;
} __attribute__((packed));

struct RSDT
{
	SDT_header header;
	uint32_t entries[];
} __attribute__((packed));

struct MADT : public SDT_header
{
	uint32_t localApicAddr;
	uint32_t flags;
} __attribute__((packed));

struct MADT_EntryHeader
{
	uint8_t type;
	uint8_t length;
} __attribute__((packed));

struct ProcessorLocal : public MADT_EntryHeader
{
	uint8_t acpi_processor_id;
	uint8_t apic_id;
	uint32_t flags;
} __attribute__((packed));
struct XSDP_t
{
	char signature[8];
	uint8_t checksum;
	char oemid[6];
	uint8_t revision;
	uint32_t rsdtAdress; // deprecated

	uint32_t length;
	uint64_t xsdpAdress;
	uint8_t ExtendedChecksum;
	uint8_t reserved[3];
} __attribute__((packed));

struct XSDT
{
	SDT_header header;
	uint64_t entries[];
} __attribute__((packed));

bool verify_checksum(const void *data, uint32_t length);
SDT_header *findTable(const char *signature);
List<CPU> getAllCpu();
}; // namespace ACPI
extern "C"
{
#endif // __cplusplus
	void initACPI();
	int qttCpu();

#ifdef __cplusplus
}
#endif

#endif // ACPI__H
