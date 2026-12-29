#include "kernel/CPU/ACPI.h"
#include "kernel/CPU/CPU.h"
#include "kernel/memory/manager.h"
#include <kernel/kernel.h>
#include <utils/debug/debug.h>
#include <arch/i386/memory/VMM.h>
#include <drivers/vga/vga.h>
#include <boot/boot.h>

void kmain(uint32_t magic, const multiboot_info_t *mbi);
int atexit(void (*func)(void));

void kmain(uint32_t magic, const multiboot_info_t *mbi)
{
	if (magic != 0x2BADB002 || !(mbi->flags & (1 << 6)))
	{
		return;
	}

	kprint("Welcome to ", WHITE);
	kprint("blumix-os \n\n", RED);
	kprint("Site: https://docs.blumix.dpdns.org/ \n", WHITE);
	gdt_init();
	idt_init();
	init_PMM(mbi);
	vmm_init(mbi);
	kmalloc_init();
	initACPI();
	kprintHex(qttCpu(), RED);
	initAllCpu();
	debug("test");
	while (1)
	{
		asm volatile("hlt");
	}
}
int atexit(void (*func)(void))
{
	(void)func;
	return 0;
}
