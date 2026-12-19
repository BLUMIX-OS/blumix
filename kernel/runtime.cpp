#include <stddef.h>

extern "C" void* memset(void* dest, int val, size_t len);

void operator delete(void *ptr) noexcept
{
	(void)ptr;
}

void operator delete(void *ptr, size_t size) noexcept
{
	(void)ptr;
	(void)size;
}

#include <stddef.h>
#include <stdint.h>

extern "C" void* memset(void* dest, int val, size_t len) {
    uint8_t* ptr = (uint8_t*)dest;
    while (len-- > 0) {
        *ptr++ = (uint8_t)val;
    }
    return dest;
}
