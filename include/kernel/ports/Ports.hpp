
/*
 * BLUMIX Operating System
 *
 * File:        Ports.hpp
 * Description: Provides abstractions for accessing hardware I/O ports
 *              using 8-bit, 16-bit and 32-bit operations.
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
 * but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * You should have received a copy of the GNU General Public License
 * along with BLUMIX. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef __PORTS_HPP
#define __PORTS_HPP

#include <stdint.h>

/**
 * @brief Base class for hardware I/O port access.
 *
 * Stores the I/O port address shared by the derived port classes.
 */
class Port
{
      protected:
	uint16_t port; /**< Hardware I/O port address. */

	/**
	 * @brief Constructs a Port with the specified I/O address.
	 *
	 * @param port Hardware I/O port address.
	 */
	explicit Port(uint16_t port);

	/**
	 * @brief Virtual destructor.
	 *
	 * Allows derived port objects to be safely destroyed through
	 * a pointer to the base class.
	 */
	virtual ~Port() = default;
};

/**
 * @brief Provides 8-bit hardware I/O port operations.
 *
 * Supports reading and writing one byte to an I/O port.
 */
class Port8Bit : public Port
{
      public:
	/**
	 * @brief Constructs an 8-bit port interface.
	 *
	 * @param port Hardware I/O port address.
	 */
	explicit Port8Bit(uint16_t port);

	/**
	 * @brief Reads one byte from the I/O port.
	 *
	 * @return The 8-bit value read from the port.
	 */
	virtual uint8_t Read();

	/**
	 * @brief Writes one byte to the I/O port.
	 *
	 * @param value 8-bit value to write.
	 */
	virtual void Write(uint8_t value);
};

/**
 * @brief Provides 8-bit I/O operations with an additional delay.
 *
 * Useful for legacy hardware ports that require a delay after writes.
 */
class Port8BitSlow : public Port8Bit
{
      public:
	/**
	 * @brief Constructs an 8-bit slow port interface.
	 *
	 * @param port Hardware I/O port address.
	 */
	explicit Port8BitSlow(uint16_t port);

	/**
	 * @brief Writes one byte to the port with an additional delay.
	 *
	 * @param value 8-bit value to write.
	 */
	virtual void Write(uint8_t value) override;
};

/**
 * @brief Provides 16-bit hardware I/O port operations.
 *
 * Supports reading and writing two bytes to an I/O port.
 */
class Port16Bit : public Port
{
      public:
	/**
	 * @brief Constructs a 16-bit port interface.
	 *
	 * @param port Hardware I/O port address.
	 */
	explicit Port16Bit(uint16_t port);

	/**
	 * @brief Reads a 16-bit value from the I/O port.
	 *
	 * @return The 16-bit value read from the port.
	 */
	virtual uint16_t Read();

	/**
	 * @brief Writes a 16-bit value to the I/O port.
	 *
	 * @param value 16-bit value to write.
	 */
	virtual void Write(uint16_t value);
};

/**
 * @brief Provides 32-bit hardware I/O port operations.
 *
 * Supports reading and writing four bytes to an I/O port.
 */
class Port32Bit : public Port
{
      public:
	/**
	 * @brief Constructs a 32-bit port interface.
	 *
	 * @param port Hardware I/O port address.
	 */
	explicit Port32Bit(uint16_t port);

	/**
	 * @brief Reads a 32-bit value from the I/O port.
	 *
	 * @return The 32-bit value read from the port.
	 */
	virtual uint32_t Read();

	/**
	 * @brief Writes a 32-bit value to the I/O port.
	 *
	 * @param value 32-bit value to write.
	 */
	virtual void Write(uint32_t value);
};

#endif
