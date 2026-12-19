#ifndef BITS_H
#define BITS_H

#include <stdint.h>
#include <stddef.h>

#define BIT_SET(val, bit) ((val) |= (1ULL << (bit)))
#define BIT_CLEAR(val, bit) ((val) &= ~(1ULL << (bit)))
#define BIT_TOGGLE(val, bit) ((val) ^= (1ULL << (bit)))
#define BIT_CHECK(val, bit) (((val) >> (bit)) & 1ULL)

#define BIT_MASK(len) ((1ULL << (len)) - 1ULL)

#define BIT_RANGE_MASK(start, end) (BIT_MASK((end) - (start) + 1) << (start))

#define BIT_EXTRACT(val, start, end) (((val) >> (start)) & BIT_MASK((end) - (start) + 1))

#define BIT_INSERT(target, new_val, start, end)                                                    \
	do                                                                                         \
	{                                                                                          \
		uint64_t _mask = BIT_RANGE_MASK((start), (end));                                   \
		(target) = ((target) & ~_mask) | (((uint64_t)(new_val) << (start)) & _mask);       \
	} while (0)

#define BIT_COPY_RANGE(dst, dst_start, dst_end, src, src_start)                                    \
	do                                                                                         \
	{                                                                                          \
		uint64_t _len = (dst_end) - (dst_start) + 1;                                       \
		uint64_t _extracted = ((src) >> (src_start)) & BIT_MASK(_len);                     \
		BIT_INSERT((dst), _extracted, (dst_start), (dst_end));                             \
	} while (0)

#define BIT_SCATTER_ARR(target, val, arr)                                                          \
	bit_scatter((target), (val), (arr), sizeof(arr) / sizeof((arr)[0]))

#define BIT_GATHER_ARR(source, arr) bit_gather((source), (arr), sizeof(arr) / sizeof((arr)[0]))

static inline uint32_t bit_scatter(uint32_t target, uint32_t val, const uint8_t *b, size_t count)
{
	for (size_t i = 0; i < count; i++)
	{
		uint8_t pos = b[i];

		target &= ~(1U << pos);

		target |= ((val >> i) & 1U) << pos;
	}
	return target;
}

static inline uint32_t bit_gather(uint32_t source, const uint8_t *b, size_t count)
{
	uint32_t result = 0;
	for (size_t i = 0; i < count; i++)
	{
		uint8_t pos = b[i];
		result |= ((source >> pos) & 1U) << i;
	}
	return result;
}

#endif // BITS_H
