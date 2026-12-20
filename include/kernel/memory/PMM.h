#ifndef __PMM_HPP
#define __PMM_HPP

#include "kernel/boot.h"
#include <stdint.h>

#define PMM_STACK_SIZE 1048576
#define PAGE_SIZE 4096
#ifdef __cplusplus
#include "utils/stack/stack.hpp"
class PMM
{
      private:
	Stack<uintptr_t> stack;

      public:

	PMM(uintptr_t start, uintptr_t end);
	PMM() = default;
	uintptr_t allocate_frame();
	void free_frame(uintptr_t address);
};

#endif

#ifdef __cplusplus
extern "C"
{
#endif

	extern char __ehdr_start[];
	extern char _end[];
	void init_PMM(const multiboot_info_t *mbi);

#ifdef __cplusplus
}
PMM& getPMM();
#endif

#endif
