
/*
 * BLUMIX Operating System
 *
 * File:        kernel.h
 * Description: Central header that provides access to the main
 *              kernel interfaces and subsystem headers.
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

#ifndef KERNEL_H
#define KERNEL_H

/**
 * @brief C-compatible kernel subsystem interfaces.
 *
 * Includes the interfaces for GDT, IDT, physical memory management,
 * memory management, timekeeping and ACPI.
 */
#include <kernel/gdt/GDT.h>
#include <kernel/idt/idt.h>
#include <kernel/memory/PMM.h>
#include <kernel/memory/manager.h>
#include <kernel/clock/Time.h>
#include <kernel/CPU/ACPI.h>

/**
 * @brief C++-specific kernel interfaces.
 *
 * These headers expose C++ classes and structures for managing
 * the GDT, IDT and hardware I/O ports.
 */
#ifdef __cplusplus
#include <kernel/gdt/GDT.hpp>
#include <kernel/idt/IDT.hpp>
#include <kernel/ports/Ports.hpp>
#endif // __cplusplus

#endif // KERNEL_H
