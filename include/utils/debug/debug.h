#ifndef DEBUG_H
#define DEBUG_H
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

	void debug(const char *str);
	const char *uint64_to_str(uint64_t value, char *buffer);
#ifdef __cplusplus
}
#endif

#endif // DEBUG_H
