[BITS 16]
section .text
global ap_trampoline_start
global ap_trampoline_data
global ap_trampoline_end

%define TRAMPOLINE_BASE 0x8000
%define OFFSET(label) (TRAMPOLINE_BASE + (label - ap_trampoline_start))

ap_trampoline_start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax

    lgdt [OFFSET(gdt_ptr)]

    mov eax, cr0
    or eax, 1              
    mov cr0, eax

    jmp 0x08:OFFSET(pm32_entry)

[BITS 32]
pm32_entry:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, [OFFSET(ap_stack)]
    push dword [OFFSET(ap_cpuid)]
    push dword 0
     
    jmp [OFFSET(ap_entry)]      

align 8
gdt_start:
    dq 0x0000000000000000       
    dq 0x00CF9A000000FFFF      
    dq 0x00CF92000000FFFF      
gdt_end:

gdt_ptr:
    dw gdt_end - gdt_start - 1
    dd OFFSET(gdt_start)

align 4
ap_trampoline_data:
ap_stack: dd 0
ap_entry: dd 0
ap_cpuid: dd 0

ap_trampoline_end:
