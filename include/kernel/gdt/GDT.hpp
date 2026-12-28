#ifndef __GDT_HPP
#define __GDT_HPP

#include <stdint.h>
#include <i386/segments/TSS.hpp>
#include <utils/stack/stack.hpp>

#define MAX_CPUS 32
extern "C" void load_segments();

struct GDTPointer
{
	uint16_t limit;
	uint32_t base;
} __attribute__((packed));

class GlobalDescritorTable
{
      public:
	class SegmentDescritor
	{
	      private:
		uint16_t limit_low = 0;	 // Bits 0-15 of limit
		uint16_t base_low = 0;	 // Bits 0-15 of base
		uint8_t base_middle = 0; // Bits 16-23 of base
		uint8_t access_byte = 0; // Access Byte
		uint8_t limit_flags = 0; // 4 bits of limit + 4 bits of flags
		uint8_t base_high = 0;	 // Bits 24-31 of base
	      public:
		SegmentDescritor() = default;
		SegmentDescritor(uint32_t base, uint32_t limit, uint8_t access, uint8_t flags);
		uint32_t getBase();
		uint32_t getLimit();
	} __attribute__((packed));

      public:
	GlobalDescritorTable();
	~GlobalDescritorTable();
	SegmentDescritor nullDescritor;

	SegmentDescritor codeSegment;
	SegmentDescritor dataSegment;

	SegmentDescritor userCodeSegment;
	SegmentDescritor userDataSegment;

	SegmentDescritor tssSegments[MAX_CPUS];
	TSS tss_list[MAX_CPUS];
	Stack<uint32_t> tssStack[MAX_CPUS];

	static uint16_t getCodeSegment();
	static uint16_t getDataSegment();
	void install_for_ap(uint32_t cpu_id);
	void load_tss(uint32_t cpu_id);
	static uint32_t getCurrentCpuId();
	void setKernelStackForCurrentCpu(uint32_t esp0);
	static uint16_t getTSSSegment(uint32_t index);
};
GlobalDescritorTable &get_gdt();

#endif