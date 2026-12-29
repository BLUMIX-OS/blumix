/*
 * BLUMIX Operating System
 *
 * File:        Time.cpp
 * Description: Implements kernel timekeeping functions, including
 *              system uptime calculation, timestamp retrieval,
 *              TSC calibration and millisecond/microsecond delays
 *              using the ACPI Power Management Timer.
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
#include <stdint.h>
#include <kernel/clock/Time.h>
#include <kernel/CPU/ACPI.h>

static uint64_t timeInit = 0;

extern "C" void initialize()
{
	ACPI::calibrateTSCKhz();
	timeInit = ACPI::readPMTimer();
}

uint64_t Time::getUptime()
{
	uint32_t current = ACPI::readPMTimer();
	uint32_t mask = ACPI::isPMTimer32Bit() ? 0xFFFFFFFF : 0x00FFFFFF;

	uint32_t elapsed = (current - timeInit) & mask;

	constexpr uint64_t MULTIPLIER = (1000ULL << 32) / ACPI::ACPI_PM_TIMER_FREQ;

	return (static_cast<uint64_t>(elapsed) * MULTIPLIER) >> 32;
}

uint64_t Time::getTimestamp()
{
	return ACPI::readPMTimer();
}

void Time::sleep_ms(uint32_t ms)
{
	ACPI::sleep_ms(ms);
}

void Time::sleep_us(uint32_t us)
{
	ACPI::sleep_us(us);
}