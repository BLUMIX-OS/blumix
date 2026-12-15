#ifndef __IDT_HPP
#define __IDT_HPP
#include <stdint.h>

struct Registers {
    uint32_t ds;                                     
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax; 
    uint32_t int_no, err_code;                       
    uint32_t eip, cs, eflags, useresp, ss;           
};

struct IDTPointer
{
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));
class IDT
{
public:
    class Descriptor
    {
    private:
        uint16_t offset_low;
        uint16_t selector;
        uint8_t zero;
        uint8_t type_attributes;
        uint16_t offset_high;

    public:
        Descriptor(); 
        Descriptor(uint32_t offset, uint16_t selector, uint8_t type_attributes);
        uint32_t getOffset();
    } __attribute__((packed));

private:
    Descriptor descriptors[256];
    IDTPointer pointer;
public:
    IDT();
    void add(Descriptor Descriptor, int i);
    void load();
};
extern "C" void isr_handler(Registers* regs);
#endif