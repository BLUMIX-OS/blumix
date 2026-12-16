#include "kernel/IDT.hpp"
#include "kernel/vga.h"
#include "kernel/idt.h"

#include <stdint.h>

static IDT kernel_idt;

IDT::Descriptor::Descriptor() {
    this->offset_low = 0;
    this->selector = 0;
    this->zero = 0;
    this->type_attributes = 0;
    this->offset_high = 0;
}
IDT::IDT() : pointer{0, 0} {}
IDT::Descriptor::Descriptor(uint32_t offset, uint16_t selector, uint8_t type_attributes) {
    this->offset_low = offset & 0xFFFF;
    this->selector = selector;
    this->zero = 0;
    this->type_attributes = type_attributes;
    this->offset_high = (offset >> 16) & 0xFFFF;
}

uint32_t IDT::Descriptor::getOffset() const {
    return ((uint32_t)this->offset_high << 16) | this->offset_low;
}

void IDT::add(Descriptor descriptor, int i) {
    if (i >= 0 && i < 256) {
        this->descriptors[i] = descriptor;
    }
}
extern "C" uint32_t isr_stub_table[];
void IDT::load() {
    this->pointer.limit = (sizeof(Descriptor) * 256) - 1;
    this->pointer.base = (uint32_t)&this->descriptors[0];

    for (int i = 0; i < 32; i++) {
        this->add(IDT::Descriptor(isr_stub_table[i], 0x08, 0x8E), i);
    }

    asm volatile("lidt (%0)" : : "r"(&this->pointer) : "memory");
}

extern "C" void isr_handler(const Registers* regs) {
    kprint("todo: not implemented\n", GREEN);
}

extern "C" void idt_init() {
    kernel_idt.load();
    kprint("IDT successfully loaded!\n", GREEN);
}