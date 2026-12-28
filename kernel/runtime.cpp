#include <stddef.h>
#include <stdint.h>
#include <memory.h>

extern "C" void *memset(void *dest, int val, size_t len);

extern "C" void *memcpy(void *dest, const void *src, size_t n)
{
	uint8_t *d = static_cast<uint8_t *>(dest);
	const uint8_t *s = static_cast<const uint8_t *>(src);
	for (size_t i = 0; i < n; i++)
	{
		d[i] = s[i];
	}
	return dest;
}

extern "C" void *memset(void *dest, int val, size_t len)
{
	uint8_t *ptr = reinterpret_cast<uint8_t *>(dest);
	while (len-- > 0)
	{
		*ptr++ = (uint8_t)val;
	}
	return dest;
}
