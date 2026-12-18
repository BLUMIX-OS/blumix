#ifndef STACK_HPP
#define STACK_HPP

#include <stdint.h>
#include <stddef.h>

template <typename T> class Stack
{
      private:
	uintptr_t bottom;
	uintptr_t top;
	uintptr_t pointer;

	size_t size;

      public:
	Stack(uintptr_t bottom, uintptr_t top);
	Stack();

	bool push(T value);
	bool pop();
	bool peek(T *out) const;

	uintptr_t getTop() const;
	uintptr_t getPointer() const;
	size_t getSize() const;

	bool isFull() const;
	bool isEmpty() const;
};

#endif