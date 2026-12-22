#ifndef TSS__HPP
#define TSS__HPP

#include <stdint.h>

class TSS{
private:
    uint16_t previousTaskLink;
    uint16_t reserved1;
    
    uint32_t esp0;
    
    uint16_t SS0;
    uint16_t reserved2;

    uint32_t esp1;

    uint16_t ss1;
    uint16_t reserved3;

    uint32_t esp2;

    uint16_t ss2;
    uint16_t reserved4;

    uint32_t CR3;

    uint32_t EIP;

    uint32_t EFLAGS;

    uint32_t EAX;

    uint32_t ECX;

    uint32_t EDX;

    uint32_t EBX;

    uint32_t ESP;

    uint32_t EBP;

    uint32_t ESI;

    uint32_t EDI;

    uint16_t ES;
    uint16_t reserved5;

    uint16_t CS;
    uint16_t reserved6;

    uint16_t SS;
    uint16_t reserved7;

    uint16_t DS;
    uint16_t reserved8;

    uint16_t FS;
    uint16_t reserved9;

    uint16_t GS;
    uint16_t reserved10;

    uint16_t LDT;
    uint16_t reserved11;

    uint16_t reserved12;
    uint16_t IOMapBaseAddress;

    uint32_t SSP;
public:
    TSS();
    void setKernelStack(uint16_t stackSegment, uint32_t stackPointer);

}__attribute__((packed));

static_assert(sizeof(TSS) == 108, "Alignment error in TSS size");


#endif // TSS__HPP