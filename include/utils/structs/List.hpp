#ifndef LIST__HPP
#define LIST__HPP

#include <stddef.h>

template <typename T> class List
{
      private:
	static constexpr size_t ITEMS_PER_PAGE = (sizeof(T) > 4096) ? 1 : (4096 / sizeof(T));
	static constexpr size_t MAX_PAGES = 64;

	size_t page_count = 0;
	size_t count = 0;
	T *array[MAX_PAGES];

      public:
	List();
	~List();
	bool add(const T &item);

	size_t size() const
	{
		return count;
	}

	T &operator[](size_t index)
	{
		return array[index / ITEMS_PER_PAGE][index % ITEMS_PER_PAGE];
	}
	const T &operator[](size_t index) const
	{
		return array[index / ITEMS_PER_PAGE][index % ITEMS_PER_PAGE];
	}
};

#include <utils/structs/List.tpp>

#endif // LIST__HPP
