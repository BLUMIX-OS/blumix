
/*
 * BLUMIX Operating System
 *
 * File:        Time.hpp
 * Description: Declares kernel timekeeping utilities, including
 *              uptime measurement, timestamp retrieval and
 *              millisecond/microsecond delays.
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

#ifndef TIME__HPP
#define TIME__HPP

#include <stdint.h>

#ifdef __cplusplus

namespace Time
{
/*
 * Returns the time elapsed since the kernel timekeeping
 * subsystem was initialized.
 *
 * Returns:
 *   System uptime in milliseconds.
 */
uint64_t getUptime();

/*
 * Reads and returns the current raw ACPI Power Management
 * Timer counter value.
 *
 * Returns:
 *   Current PM Timer counter value.
 *
 * Note:
 *   This is a raw hardware counter, not a timestamp in
 *   milliseconds or seconds.
 */
uint64_t getTimestamp();

/*
 * Suspends execution for the specified number of milliseconds.
 *
 * Parameters:
 *   ms - Duration of the delay in milliseconds.
 */
void sleep_ms(uint32_t ms);

/*
 * Suspends execution for the specified number of microseconds.
 *
 * Parameters:
 *   us - Duration of the delay in microseconds.
 */
void sleep_us(uint32_t us);

}; // namespace Time

extern "C"
{
#endif // __cplusplus

	/*
	 * Initializes the kernel timekeeping subsystem.
	 *
	 * Calibrates the CPU TSC and establishes the initial
	 * reference value for system uptime.
	 */
	void initialize();

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // TIME__HPP
