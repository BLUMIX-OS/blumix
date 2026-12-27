#ifndef MANAGER__H
#define MANAGER__H

#include <stddef.h>
#include <stdint.h>

void *kmalloc(size_t size);
void kfree(void *ptr);
#ifdef __cplusplus
extern "C"
{
#endif
	void kmalloc_init();
#ifdef __cplusplus
}
#endif
#endif // MANAGER__H