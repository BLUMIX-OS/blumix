/*
 * BLUMIX Operating System
 *
 * File:        ACPI.h
 * Description: Defines ACPI structures, tables and interfaces
 *              for hardware discovery, processor enumeration,
 *              power management timer access and CPU calibration.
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

#ifndef ACPI__H
#define ACPI__H

#ifdef __cplusplus

#include <stdint.h>
#include <kernel/CPU/CPU.h>
#include <utils/structs/List.hpp>

namespace ACPI
{

/*
 * Standard ACPI System Description Table header.
 * Contains identification, size, revision and checksum
 * information shared by ACPI system description tables.
 */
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

/*
 * Root System Description Pointer (RSDP).
 * Provides the information required to locate the RSDT
 * and discover other ACPI system description tables.
 */
struct RSDP_t
{
	char signature[8];
	uint8_t checksum;
	char oemid[6];
	uint8_t revision;
	uint32_t rsdtAdress;
} __attribute__((packed));

/*
 * Root System Description Table (RSDT).
 * Contains references to other ACPI tables using
 * 32-bit physical addresses.
 */
struct RSDT
{
	SDT_header header;
	uint32_t entries[];
} __attribute__((packed));

/*
 * Multiple APIC Description Table (MADT).
 * Describes the local APIC address and processor/APIC
 * configuration entries available in the system.
 */
struct MADT : public SDT_header
{
	uint32_t localApicAddr;
	uint32_t flags;
} __attribute__((packed));

/*
 * Common header for MADT entries.
 * Identifies the entry type and its total length.
 */
struct MADT_EntryHeader
{
	uint8_t type;
	uint8_t length;
} __attribute__((packed));

/*
 * Processor Local APIC entry in the MADT.
 * Identifies a processor and its associated APIC ID,
 * together with flags describing its enabled state.
 */
struct ProcessorLocal : public MADT_EntryHeader
{
	uint8_t acpi_processor_id;
	uint8_t apic_id;
	uint32_t flags;
} __attribute__((packed));

/*
 * Extended System Description Pointer (XSDP).
 * ACPI 2.0+ structure containing the 64-bit address
 * of the XSDT and an extended checksum.
 */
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

/*
 * ACPI Generic Address Structure (GAS).
 * Describes the address space, access width, offset
 * and address of a hardware register.
 */
struct GenericAddressStructure
{
	uint8_t AddressSpace;
	uint8_t BitWidth;
	uint8_t BitOffset;
	uint8_t AccessSize;
	uint64_t Address;
} __attribute__((packed));

/*
 * Fixed ACPI Description Table (FADT).
 * Provides fixed hardware configuration information,
 * including power management registers, timer blocks,
 * firmware references and ACPI feature flags.
 */
struct FADT : public SDT_header
{
	uint32_t FirmwareCtrl;
	uint32_t Dsdt;

	// field used in ACPI 1.0; no longer in use, for compatibility only
	uint8_t Reserved;

	uint8_t PreferredPowerManagementProfile;
	uint16_t SCI_Interrupt;
	uint32_t SMI_CommandPort;
	uint8_t AcpiEnable;
	uint8_t AcpiDisable;
	uint8_t S4BIOS_REQ;
	uint8_t PSTATE_Control;
	uint32_t PM1aEventBlock;
	uint32_t PM1bEventBlock;
	uint32_t PM1aControlBlock;
	uint32_t PM1bControlBlock;
	uint32_t PM2ControlBlock;
	uint32_t PMTimerBlock;
	uint32_t GPE0Block;
	uint32_t GPE1Block;
	uint8_t PM1EventLength;
	uint8_t PM1ControlLength;
	uint8_t PM2ControlLength;
	uint8_t PMTimerLength;
	uint8_t GPE0Length;
	uint8_t GPE1Length;
	uint8_t GPE1Base;
	uint8_t CStateControl;
	uint16_t WorstC2Latency;
	uint16_t WorstC3Latency;
	uint16_t FlushSize;
	uint16_t FlushStride;
	uint8_t DutyOffset;
	uint8_t DutyWidth;
	uint8_t DayAlarm;
	uint8_t MonthAlarm;
	uint8_t Century;

	// reserved in ACPI 1.0; used since ACPI 2.0+
	uint16_t BootArchitectureFlags;

	uint8_t Reserved2;
	uint32_t Flags;

	// 12 byte structure; see below for details
	GenericAddressStructure ResetReg;

	uint8_t ResetValue;
	uint8_t Reserved3[3];

	uint64_t X_FirmwareControl;
	uint64_t X_Dsdt;

	GenericAddressStructure X_PM1aEventBlock;
	GenericAddressStructure X_PM1bEventBlock;
	GenericAddressStructure X_PM1aControlBlock;
	GenericAddressStructure X_PM1bControlBlock;
	GenericAddressStructure X_PM2ControlBlock;
	GenericAddressStructure X_PMTimerBlock;
	GenericAddressStructure X_GPE0Block;
	GenericAddressStructure X_GPE1Block;
} __attribute__((packed));

/*
 * Extended System Description Table (XSDT).
 * Contains references to ACPI tables using 64-bit
 * physical addresses, extending the RSDT mechanism.
 */
struct XSDT
{
	SDT_header header;
	uint64_t entries[];
} __attribute__((packed));

/*
 * Frequency of the ACPI Power Management Timer,
 * expressed in Hz.
 */
constexpr uint32_t ACPI_PM_TIMER_FREQ = 3579545;

/*
 * Validates an ACPI table checksum.
 *
 * Parameters:
 *   data   - Pointer to the table data.
 *   length - Number of bytes included in the checksum.
 *
 * Returns:
 *   true if the checksum is valid; otherwise false.
 */
bool verify_checksum(const void *data, uint32_t length);

/*
 * Searches the available ACPI tables for a table
 * matching the specified four-character signature.
 *
 * Parameters:
 *   signature - ACPI table signature to search for.
 *
 * Returns:
 *   Pointer to the matching table header.
 */
SDT_header *findTable(const char *signature);

/*
 * Retrieves the CPUs described by the system ACPI
 * processor configuration.
 *
 * Returns:
 *   List containing the discovered CPU objects.
 */
List<CPU> getAllCpu();

/*
 * Reads the current ACPI Power Management Timer counter.
 *
 * Returns:
 *   Raw PM Timer counter value.
 */
uint32_t readPMTimer();

/*
 * Suspends execution for the specified number
 * of milliseconds.
 *
 * Parameters:
 *   ms - Delay duration in milliseconds.
 */
void sleep_ms(uint32_t ms);

/*
 * Suspends execution for the specified number
 * of microseconds.
 *
 * Parameters:
 *   us - Delay duration in microseconds.
 */
void sleep_us(uint32_t us);

/*
 * Calibrates the CPU Time Stamp Counter (TSC)
 * using the ACPI Power Management Timer as reference.
 *
 * Returns:
 *   Calibrated TSC frequency in kHz.
 */
uint32_t calibrateTSCKhz();

/*
 * Retrieves the physical address of the Local APIC
 * obtained from the ACPI configuration.
 *
 * Returns:
 *   Local APIC physical address.
 */
uint64_t getLocalApicAddress();

/*
 * Checks whether the ACPI PM Timer uses a 32-bit
 * counter instead of the standard 24-bit counter.
 *
 * Returns:
 *   true if the timer is 32-bit; otherwise false.
 */
bool isPMTimer32Bit();

}; // namespace ACPI

extern "C"
{
#endif // __cplusplus

	/*
	 * Initializes the ACPI subsystem.
	 * Discovers and processes the ACPI tables required
	 * for hardware and processor configuration.
	 */
	void initACPI();

	/*
	 * Returns the number of CPUs detected by the
	 * ACPI subsystem.
	 *
	 * Returns:
	 *   Number of discovered CPUs.
	 */
	int qttCpu();

#ifdef __cplusplus
}
#endif

#endif // ACPI__H
