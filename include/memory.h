#ifndef MEMORY__H
#define MEMORY__H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

	void *memcpy(void *dest, const void *src, size_t n);

#ifdef __cplusplus
}
#endif
#endif
