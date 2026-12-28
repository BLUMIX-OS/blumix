#ifndef CPU__H
#define CPU__H

#include <stdint.h>
struct CPU
{
	uint32_t ACPIProcessorID;
	uint32_t APICID;
};

struct ApMailbox
{
	uint32_t stack;
	uint32_t entry;
	uint32_t cpuid;
} __attribute__((packed));

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus
	void ap_entry(uint32_t cpuid);
	void initAllCpu();
#ifdef __cplusplus
}
#endif // __cplusplus
void start_single_ap(uint32_t cpuid, uint32_t stack_top);
#endif // CPU__H