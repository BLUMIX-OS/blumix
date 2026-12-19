#include "kernel/boot.h"
#include "kernel/vga.h"
#include "kernel/GDT.h"
#include "kernel/idt.h"
#include "utils/debug/debug.h"
#include "kernel/memory/PMM.h"
#include "i386/memory/VMM.h"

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
