#include <1386/segments/TSS.hpp>

TSS::TSS(){
    __builtin_memset(this, 0, sizeof(TSS));
    IOMapBaseAddress = sizeof(TSS);
}

void TSS::setKernelStack(uint16_t stackSegment, uint32_t stackPointer){
    SS0 = stackSegment;
    esp0 = stackPointer;
}