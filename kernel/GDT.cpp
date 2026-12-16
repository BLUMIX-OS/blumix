#include "kernel/GDT.hpp"
#include "kernel/GDT.h"
#include "kernel/vga.h"

GlobalDescritorTable::GlobalDescritorTable()
    : nullDescritor(0, 0, 0, 0), codeSegment(0x00000000, 0x000FFFFF, 0x9A, 0xC),
      dataSegment(0x00000000, 0x000FFFFF, 0x92, 0xC) {

    GDTPointer gdtr;

    gdtr.limit = sizeof(SegmentDescritor) * 3 - 1;
    gdtr.base = (uint32_t)&nullDescritor;

    asm volatile("lgdt %0" : : "m"(gdtr) : "memory");
    load_segments();

    GDTPointer check;
    asm volatile("sgdt %0" : "=m"(check));

    kprint("GDT Base: ", GREEN);
    kprintHex(check.base, GREEN);

    kprint("\nGDT Limit: ", GREEN);
    kprintHex(check.limit, GREEN);
    kprint("\n", GREEN);
}

GlobalDescritorTable::SegmentDescritor::SegmentDescritor(uint32_t base, uint32_t limit,
                                                         uint8_t access, uint8_t flags) {

    // Limit: 20 bits
    limit_low = limit & 0xFFFF;

    // Base: 32 bits
    base_low = base & 0xFFFF;
    base_middle = (base >> 16) & 0xFF;
    base_high = (base >> 24) & 0xFF;

    // Access Byte
    access_byte = access;

    limit_flags = ((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4);
}
GlobalDescritorTable::~GlobalDescritorTable() {}

uint16_t GlobalDescritorTable::getCodeSegment() {
    return (uint16_t)0x08;
}

uint16_t GlobalDescritorTable::getDataSegment() {
    return (uint16_t)0x10;
}

GlobalDescritorTable& get_gdt() {
    static GlobalDescritorTable gdt;
    return gdt;
}

void gdt_init(void) {
    (void)get_gdt();
}