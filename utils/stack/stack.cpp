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