#include <i386/segments/TSS.hpp>
#include <utils/debug/debug.h>
TSS::TSS(){
    __builtin_memset(this, 0, sizeof(TSS));
    IOMapBaseAddress = sizeof(TSS);
    debug("Create new TTS\n");
}

void TSS::setKernelStack(uint16_t stackSegment, uint32_t stackPointer){
    SS0 = stackSegment;
    esp0 = stackPointer;
}