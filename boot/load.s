MBALIGN  equ 1 << 0
MEMINFO  equ 1 << 1
FLAGS    equ MBALIGN | MEMINFO
MAGIC    equ 0x1BADB002 ; GRUB magic number, used to identify a kernel.
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM
    dd 0, 0, 0, 0, 0
    dd 0
    dd 1024
    dd 768
    dd 32

global _start:function (_start.end - _start)
_start:
    cli 
    cld
    mov esp, stack_top
    push ebx
    push eax

    extern kmain
    call kmain

    cli
.hang:
    hlt
    jmp .hang
.end:

section .bss
align 16
stack_bottom:
    resb 16384 
stack_top:
