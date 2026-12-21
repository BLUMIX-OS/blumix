#include <kernel/ports/Ports.hpp>

#include <stdint.h>

Port::Port(uint16_t port_num)
{
	this->port = port_num;
}

Port8Bit::Port8Bit(uint16_t port_num) : Port(port_num)
{
}
Port8BitSlow::Port8BitSlow(uint16_t port_num) : Port8Bit(port_num)
{
}
Port16Bit::Port16Bit(uint16_t port_num) : Port(port_num)
{
}
Port32Bit::Port32Bit(uint16_t port_num) : Port(port_num)
{
}

uint8_t Port8Bit::Read()
{
	uint8_t out;
	__asm__ volatile("inb %1, %0" : "=a"(out) : "Nd"(port));
	return out;
}
void Port8Bit::Write(uint8_t value)
{
	__asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

void Port8BitSlow::Write(uint8_t value)
{
	__asm__ volatile("outb %0, %1\njmp 1f\n1: jmp 1f\n1:" : : "a"(value), "Nd"(port));
}

uint16_t Port16Bit::Read()
{
	uint16_t out;
	__asm__ volatile("inw %1, %0" : "=a"(out) : "Nd"(port));
	return out;
}
void Port16Bit::Write(uint16_t value)
{
	__asm__ volatile("outw %0, %1" : : "a"(value), "Nd"(port));
}

uint32_t Port32Bit::Read()
{
	uint32_t out;
	__asm__ volatile("inl %1, %0" : "=a"(out) : "Nd"(port));
	return out;
}
void Port32Bit::Write(uint32_t value)
{
	__asm__ volatile("outl %0, %1" : : "a"(value), "Nd"(port));
}
