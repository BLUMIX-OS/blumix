#include "kernel/vga.h"
#include "kernel/GDT.h"
void kmain(){
    kprint("Welcome to ", WHITE);
    kprint("blumix-os \n\n", RED);
    kprint("Site: https://docs.blumix.dpdns.org/ \n", WHITE);
    gdt_init(); 
    while (1){}
}
int atexit(void (*func)(void)) {
    (void)func;
    return 0;
}

