#include "kernel/boot.h"
#include "kernel/vga.h"
#include "kernel/GDT.h"
#include "kernel/idt.h"
#include "utils/debug/debug.h"

void kmain(uint32_t magic, multiboot_info_t *mbi)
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
