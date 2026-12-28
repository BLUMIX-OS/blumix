#ifndef GDT_H
#define GDT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

	void gdt_init(void);
	void gdt_init_ap(uint32_t cpuid);

#ifdef __cplusplus
}
#endif

#endif
