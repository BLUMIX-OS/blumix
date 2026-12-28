#include <stdint.h>
#include <kernel/clock/Time.h>
#include <kernel/CPU/ACPI.h>

static uint64_t timeInit = 0;

extern "C" void initialize()
{
	ACPI::calibrateTSCKhz();
	timeInit = ACPI::readPMTimer();
}

uint64_t Time::getUptime()
{
	uint32_t current = ACPI::readPMTimer();
	uint32_t mask = ACPI::isPMTimer32Bit() ? 0xFFFFFFFF : 0x00FFFFFF;

	uint32_t elapsed = (current - timeInit) & mask;

	constexpr uint64_t MULTIPLIER = (1000ULL << 32) / ACPI::ACPI_PM_TIMER_FREQ;

	return (static_cast<uint64_t>(elapsed) * MULTIPLIER) >> 32;
}

uint64_t Time::getTimestamp()
{
	return ACPI::readPMTimer();
}

void Time::sleep_ms(uint32_t ms)
{
	ACPI::sleep_ms(ms);
}

void Time::sleep_us(uint32_t us)
{
	ACPI::sleep_us(us);
}