#include <stddef.h>
#include <kernel/memory/PMM.h>
#include <vga/vga.h>
#include <utils/stack/stack.hpp>
#include <boot/boot.h>
#include <stdint.h>
#include <utils/debug/debug.h>

static uintptr_t pmm_stack_storage[PMM_STACK_SIZE];

PMM::PMM(uintptr_t start, uintptr_t end) : stack(start, end)
{
}
static bool is_forbidden_frame(uintptr_t ptr)
{
	if (ptr < 0x100000)
	{
		return true;
	}
	if (ptr > UINTPTR_MAX - PAGE_SIZE)
	{
		return true;
	}
	uintptr_t k_start = (uintptr_t)__ehdr_start;
	uintptr_t k_end = (uintptr_t)_end;

	uintptr_t frame_end = ptr + PAGE_SIZE;

	return frame_end > k_start && ptr < k_end;
}
static PMM pmm;
uintptr_t PMM::allocate_frame()
{
	uintptr_t out;

	if (!stack.peek(&out))
	{
		return NULL;
	}

	stack.pop();
	debug("a frame was allocated\n");
	return out;
}

void PMM::free_frame(uintptr_t address)
{

	if (is_forbidden_frame(address))
	{
		return;
	}

	if (address % PAGE_SIZE != 0)
	{
		return;
	}

	if (stack.isFull())
	{
		kprint("Memory full\n", RED);
		return;
	}
	debug("another frame added\n");
	stack.push(address);
}

extern "C" void init_PMM(const multiboot_info_t *mbi)
{
	if ((mbi->flags & (1U << 6)) == 0U)
	{
		kprint("[ERROR] memory map was not provided", RED);
		return;
	}
	uintptr_t start = (uintptr_t)&pmm_stack_storage[0];
	uintptr_t end = (uintptr_t)&pmm_stack_storage[PMM_STACK_SIZE];
	pmm = PMM(start, end);

	uintptr_t current = mbi->mmap_addr;
	uintptr_t endMBI = current + mbi->mmap_length;

	while (current < endMBI)
	{
		const auto *entry = reinterpret_cast<multiboot_mmap_entry_t *>(current);

		if (entry->size < 20)
		{
			break;
		}
		uint32_t region_start = entry->addr;

		if (entry->len > UINT64_MAX - region_start)
		{
			break;
		}

		if (entry->type == 1 && entry->addr <= UINT32_MAX)
		{
			uint64_t end64 = entry->addr + entry->len;

			uint32_t aligned_start = static_cast<uint32_t>(
				(entry->addr + PAGE_SIZE - 1) & ~(uint64_t)(PAGE_SIZE - 1));

			uint32_t aligned_end =
				(end64 > UINT32_MAX)
					? 0xFFFFF000
					: static_cast<uint32_t>(end64 & ~(uint64_t)(PAGE_SIZE - 1));

			for (uint32_t frame = aligned_start; frame < aligned_end;
			     frame += PAGE_SIZE)
			{
				pmm.free_frame(static_cast<uintptr_t>(frame));
			}
		}

		current += entry->size + sizeof(entry->size);
	}
	debug("PMM initiated\n");
}

PMM &getPMM()
{
	return pmm;
}