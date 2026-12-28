#ifndef TIME__HPP
#define TIME__HPP

#include <stdint.h>
#ifdef __cplusplus

namespace Time
{

uint64_t getUptime();
uint64_t getTimestamp();

void sleep_ms(uint32_t ms);
void sleep_us(uint32_t us);
}; // namespace Time

extern "C"
{
#endif // __cplusplus

	void initialize();

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // TIME__HPP