/*
 * BLUMIX Operating System
 *
 * File:        stack.cpp
 * Description: Implements a generic template-based stack structure
 *              using a memory region defined by physical or virtual
 *              address boundaries. Provides push, pop, peek,
 *              capacity and stack state operations.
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
#include "utils/stack/stack.hpp"

template <typename T>
Stack<T>::Stack(uintptr_t bottom_addr, uintptr_t top_addr)
    : bottom(bottom_addr), top(top_addr), pointer(top_addr),
      size(top_addr >= bottom_addr ? (top_addr - bottom_addr) / sizeof(T) : 0)
{
}
template <typename T> size_t Stack<T>::getSize() const
{
	return size;
}

template <typename T> bool Stack<T>::isFull() const
{
	return pointer < bottom + sizeof(T);
}

template <typename T> bool Stack<T>::isEmpty() const
{
	return pointer == top;
}

template <typename T> bool Stack<T>::peek(T *out) const
{
	if (isEmpty() || out == nullptr)
	{
		return false;
	}
	*out = *reinterpret_cast<const T *>(pointer);
	return true;
}

template <typename T> uintptr_t Stack<T>::getTop() const
{
	return pointer;
}

template <typename T> uintptr_t Stack<T>::getPointer() const
{
	return pointer;
}

template <typename T> bool Stack<T>::pop()
{
	if (isEmpty())
	{
		return false;
	}
	pointer += sizeof(T);
	return true;
}

template <typename T> bool Stack<T>::push(T value)
{
	if (isFull())
	{
		return false;
	}
	pointer -= sizeof(T);
	*reinterpret_cast<T *>(pointer) = value;

	return true;
}

template <typename T> Stack<T>::Stack()
{
}
template class Stack<uintptr_t>;