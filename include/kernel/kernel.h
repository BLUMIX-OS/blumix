#ifndef KERNEL_H
#define KERNEL_H

#include <kernel/gdt/GDT.h>
#include <kernel/idt/idt.h>
#include <kernel/memory/PMM.h>
#include <kernel/memory/maneger.h>
#include <kernel/clock/Time.h>
#include <kernel/CPU/ACPI.h>
#ifdef __cplusplus
#include <kernel/gdt/GDT.hpp>
#include <kernel/idt/IDT.hpp>
#include <kernel/ports/Ports.hpp>
#endif // __cplusplus

#endif // KERNEL_H
