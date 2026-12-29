
/*
 * BLUMIX Operating System
 *
 * File:        Heap.cpp
 * Description: Implements the kernel heap memory allocator.
 *
 *              Provides dynamic memory allocation and deallocation
 *              through kmalloc() and kfree(), including heap
 *              expansion, block splitting and free block merging.
 *
 *              Also provides global C++ new and delete operators
 *              backed by the kernel heap allocator.
 *
 * Copyright (C) 2026 BLUMIX-OS Contributors
 *
 * Authors:
 *   LuisOtavio13
 *
 * Maintainers:
 *   LuisOtavio13
 *   BrunoRNS
 *
 * Version:     0.0.2
 * License:     GNU General Public License v3.0 or later
 *
 * This file is part of BLUMIX.
 *
 * BLUMIX is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published
 * by the Free Software Foundation, either version 3 of the License,
 * or (at your option) any later version.
 *
 * BLUMIX is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the GNU General Public License
 * along with BLUMIX. If not, see <https://www.gnu.org/licenses/>.
 */

#include <stdint.h>
#include <stddef.h>
#include <kernel/memory/manager.h>
#include <arch/i386/memory/VMM.h>
#include <kernel/memory/PMM.h>

struct BlockHeader
{
	size_t size;
	bool is_free;
	BlockHeader *next;
};

static constexpr uintptr_t HEAP_START = 0xD0000000;
static uintptr_t heap_end = HEAP_START;

static BlockHeader *head = nullptr;
static BlockHeader *tail = nullptr;

static inline size_t align8(size_t size)
{
	return (size + 7) & ~static_cast<size_t>(7);
}

static BlockHeader *expand_heap(size_t min_bytes)
{

	VMM_I386 &vmm = getVMM();

	size_t total_needed = min_bytes + sizeof(BlockHeader);
	size_t num_pages = (total_needed + PAGE_SIZE - 1) / PAGE_SIZE;

	PMM &pmm = getPMM();
	uintptr_t new_block_addr = heap_end;

	for (size_t i = 0; i < num_pages; i++)
	{
		uintptr_t phys = pmm.allocate_frame();
		if (phys == 0)
		{
			for (size_t j = 0; j < i; j++)
			{
				uintptr_t v = new_block_addr + (j * PAGE_SIZE);
				pmm.free_frame(vmm.virt_to_phys(v));
				vmm.unmap(v);
			}
			return nullptr;
		}
		vmm.map(heap_end, phys, 0x3);
		heap_end += PAGE_SIZE;
	}

	auto *new_block = reinterpret_cast<BlockHeader *>(new_block_addr);
	new_block->size = (num_pages * PAGE_SIZE) - sizeof(BlockHeader);
	new_block->is_free = true;
	new_block->next = nullptr;

	if (head == nullptr)
	{
		head = new_block;
		tail = new_block;
	}
	else
	{
		tail->next = new_block;
		tail = new_block;
	}

	return new_block;
}

extern "C" void kmalloc_init()
{
	if (head == nullptr)
	{
		expand_heap(PAGE_SIZE - sizeof(BlockHeader));
	}
}

void *kmalloc(size_t size)
{
	if (size == 0)
	{
		return nullptr;
	}

	size = align8(size);
	BlockHeader *curr = head;

	while (curr != nullptr)
	{
		if (curr->is_free && curr->size >= size)
		{
			break;
		}
		curr = curr->next;
	}

	if (curr == nullptr)
	{
		curr = expand_heap(size);
		if (curr == nullptr)
		{
			return nullptr;
		}
	}

	if (curr->size >= size + sizeof(BlockHeader) + 8)
	{
		auto *split_block = reinterpret_cast<BlockHeader *>(
			reinterpret_cast<uint8_t *>(curr) + sizeof(BlockHeader) + size);
		split_block->size = curr->size - size - sizeof(BlockHeader);
		split_block->is_free = true;
		split_block->next = curr->next;

		curr->size = size;
		curr->next = split_block;

		if (curr == tail)
		{
			tail = split_block;
		}
	}

	curr->is_free = false;
	return reinterpret_cast<void *>(reinterpret_cast<uint8_t *>(curr) + sizeof(BlockHeader));
}

void kfree(void *ptr)
{
	if (ptr == nullptr)
	{
		return;
	}

	auto *curr = reinterpret_cast<BlockHeader *>(reinterpret_cast<uint8_t *>(ptr) -
						     sizeof(BlockHeader));
	curr->is_free = true;

	BlockHeader *temp = head;
	while (temp != nullptr && temp->next != nullptr)
	{

		uintptr_t temp_end =
			reinterpret_cast<uintptr_t>(temp) + sizeof(BlockHeader) + temp->size;
		bool are_adjacent = (temp_end == reinterpret_cast<uintptr_t>(temp->next));

		if (temp->is_free && temp->next->is_free && are_adjacent)
		{
			if (temp->next == tail)
			{
				tail = temp;
			}
			temp->size += sizeof(BlockHeader) + temp->next->size;
			temp->next = temp->next->next;
		}
		else
		{
			temp = temp->next;
		}
	}
}
void *operator new(size_t size)
{
	return kmalloc((size != 0U) ? size : 1);
}

void *operator new[](size_t size)
{
	return kmalloc((size != 0U) ? size : 1);
}

void operator delete(void *ptr) noexcept
{
	kfree(ptr);
}

void operator delete[](void *ptr) noexcept
{
	kfree(ptr);
}

void operator delete(void *ptr, size_t /*unused*/) noexcept
{
	kfree(ptr);
}

void operator delete[](void *ptr, size_t /*unused*/) noexcept
{
	kfree(ptr);
}
