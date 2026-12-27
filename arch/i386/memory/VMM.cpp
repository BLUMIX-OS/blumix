#include <stddef.h>
#include <i386/memory/VMM.h>
#include <stddef.h>
#include <utils/bits/bits.h>
#include <kernel/memory/PMM.h>
#include <utils/debug/debug.h>

VMM_I386::VMM_I386()
{
	__builtin_memset(this->PD, 0, sizeof(this->PD));
}

uintptr_t VMM_I386::virt_to_phys(uintptr_t virt)
{
	uint32_t pd_index = (virt >> 22) & 0x3FF;
	uint32_t pt_index = (virt >> 12) & 0x3FF;
	uint32_t offset = virt & 0xFFF;

	if ((this->PD[pd_index] & 0x1) == 0)
	{
		return 0;
	}

	const uint32_t *pt = reinterpret_cast<uint32_t *>(this->PD[pd_index] & 0xFFFFF000);

	if ((pt[pt_index] & 0x1) == 0)
	{
		return 0;
	}

	uintptr_t phys_base = pt[pt_index] & 0xFFFFF000;
	return phys_base + offset;
}

void VMM_I386::map(uintptr_t virt, uintptr_t phys, uintptr_t flags)
{
	uint32_t pdi = BIT_EXTRACT(virt, 22, 31);
	uint32_t pti = BIT_EXTRACT(virt, 12, 21);

	uint32_t *pt = nullptr;
	PMM &pmm = getPMM();

	if ((this->PD[pdi] & 0x1) == 0)
	{
		uintptr_t pt_phys = pmm.allocate_frame();
		pt = reinterpret_cast<uint32_t *>(pt_phys);

		__builtin_memset(pt, 0, 4096);
		this->PD[pdi] = (pt_phys & 0xFFFFF000) | 0x3 | (flags & 0x4);
	}
	else
	{
		this->PD[pdi] |= (flags & 0x4);
		pt = reinterpret_cast<uint32_t *>(this->PD[pdi] & 0xFFFFF000);
	}

	bool was_present = (pt[pti] & 0x1) != 0;

	pt[pti] = (phys & 0xFFFFF000) | (flags | 0x1);

	if (was_present)
	{
		asm volatile("invlpg (%0)" : : "r"(virt) : "memory");
	}
}

void VMM_I386::unmap(uintptr_t virt)
{
	uint32_t pdi = BIT_EXTRACT(virt, 22, 31);
	uint32_t pti = BIT_EXTRACT(virt, 12, 21);

	if ((this->PD[pdi] & 0x1) == 0)
	{
		return;
	}
	uintptr_t pt_phys = this->PD[pdi] & 0xFFFFF000;
	uint32_t *pt = reinterpret_cast<uint32_t *>(pt_phys);
	if ((pt[pti] & 0x1) == 0)
	{
		return;
	}

	pt[pti] = 0;
	asm volatile("invlpg (%0)" : : "r"(virt) : "memory");

	for (size_t i = 0; i < 1024; i++)
	{
		if ((pt[i] & 0x1) != 0)
		{
			return;
		}
	}

	PMM &pmm = getPMM();
	pmm.free_frame(pt_phys);
	this->PD[pdi] = 0;
}

void VMM_I386::activate()
{

	uintptr_t pd_phys = reinterpret_cast<uintptr_t>(this->PD);

	asm volatile("mov %0, %%cr3" : : "r"(pd_phys) : "memory");
}

void VMM_I386::enable_paging()
{
	uint32_t cr0;
	asm volatile("mov %%cr0, %0" : "=r"(cr0));

	cr0 |= 0x80010000;

	asm volatile("mov %0, %%cr0" : : "r"(cr0) : "memory");
}

alignas(4096) static VMM_I386 vmm;
void VMM_I386::destroy()
{
	PMM &pmm = getPMM();

	for (size_t pdi = 512; pdi < 1024; pdi++)
	{

		if ((this->PD[pdi] & 0x1) != 0)
		{
			uintptr_t pt_phys = this->PD[pdi] & 0xFFFFF000;
			const uint32_t *pt = reinterpret_cast<uint32_t *>(pt_phys);

			for (size_t pti = 0; pti < 1024; pti++)
			{
				if ((pt[pti] & 0x1) != 0)
				{
					uintptr_t page_phys = pt[pti] & 0xFFFFF000;
					pmm.free_frame(page_phys);
				}
			}

			pmm.free_frame(pt_phys);
			this->PD[pdi] = 0;
		}
	}
}
namespace
{

void map_kernel_region()
{
	for (uintptr_t addr = 0; addr < 0x400000; addr += PAGE_SIZE)
	{
		vmm.map(addr, addr, 0x3);
	}

	uintptr_t k_end = (reinterpret_cast<uintptr_t>(_end) + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	for (uintptr_t addr = 0x400000; addr < k_end; addr += PAGE_SIZE)
	{
		vmm.map(addr, addr, 0x3);
	}
}

void map_mmap_entry(const multiboot_mmap_entry_t *entry)
{
	bool should_map = (entry->type >= 1 && entry->type <= 4);
	if (!should_map || entry->addr > UINT32_MAX)
	{
		return;
	}



	uint32_t start = entry->addr & ~(PAGE_SIZE - 1);
	uint64_t end64 = entry->addr + entry->len;
	uint32_t end =
		(end64 > UINT32_MAX) ? 0xFFFFF000 : ((end64 + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1));

	for (uint32_t addr = start; addr < end; addr += PAGE_SIZE)
	{
		if (addr != 0 && vmm.virt_to_phys(addr) == 0)
		{
			vmm.map(addr, addr, 0x3);
		}
	}
}

void map_multiboot_memory(const multiboot_info_t *mbi)
{
	if ((mbi->flags & (1U << 6)) == 0U)
	{
		return;
	}

	uintptr_t current = mbi->mmap_addr;
	uintptr_t endMBI = current + mbi->mmap_length;

	while (current < endMBI)
	{
		const auto *entry = reinterpret_cast<const multiboot_mmap_entry_t *>(current);
		if (entry->size < 20)
		{
			break;
		}

		map_mmap_entry(entry);
		current += entry->size + sizeof(entry->size);
	}
}

void map_framebuffer(const multiboot_info_t *mbi)
{
	if ((mbi->flags & (1U << 12)) == 0U || mbi->framebuffer_type != 1)
	{
		return;
	}

	if (mbi->framebuffer_addr > UINT32_MAX)
	{
		return;
	}

	uintptr_t fb_start = static_cast<uintptr_t>(mbi->framebuffer_addr) & ~(PAGE_SIZE - 1);
	uintptr_t fb_end = (static_cast<uintptr_t>(mbi->framebuffer_addr) +
			    (mbi->framebuffer_pitch * mbi->framebuffer_height) + PAGE_SIZE - 1) &
			   ~(PAGE_SIZE - 1);

	for (uintptr_t addr = fb_start; addr < fb_end; addr += PAGE_SIZE)
	{
		if (vmm.virt_to_phys(addr) == 0)
		{
			vmm.map(addr, addr, 0x3);
		}
	}
}

} // namespace

extern "C" void vmm_init(const multiboot_info_t *mbi)
{
	__builtin_memset(&vmm, 0, sizeof(VMM_I386));

	map_kernel_region();
	map_multiboot_memory(mbi);
	map_framebuffer(mbi);

	vmm.activate();
	VMM_I386::enable_paging();

	debug("VMM initiated and paging enabled!\n");
}

uintptr_t VMM_I386::allocate_page()
{
	PMM &pmm = getPMM();
	uintptr_t frame = pmm.allocate_frame();
	if (frame == NULL)
	{
		return NULL;
	}
	map(frame, frame, 0x3);
	return frame;
}
VMM_I386 &getVMM()
{
	return vmm;
}
VMM_I386 *VMM_I386::create_user_vmm()
{
	PMM &pmm = getPMM();

	uintptr_t frame = pmm.allocate_frame();
	VMM_I386 *uservmm = reinterpret_cast<VMM_I386 *>(frame);
	__builtin_memset(uservmm, 0, sizeof(VMM_I386));

	for (uint32_t i = 0; i < 512; i++)
	{
		uservmm->PD[i] = vmm.PD[i];
	}

	return uservmm;
}