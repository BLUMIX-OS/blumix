#ifndef LIST__HPP
#include <utils/structs/List.hpp>
#endif

#define templ template <typename T>

templ
List<T>::List() {
    for (size_t i = 0; i < MAX_PAGES; i++) {
        array[i] = nullptr;
    }
}

templ
List<T>::~List() {
    for (size_t i = 0; i < page_count; i++) {
        if (array[i] != nullptr) {
            delete[] array[i];
        }
    }
}

templ
bool List<T>::add(const T& value) {
    size_t page_idx = count / ITEMS_PER_PAGE;
    size_t offset   = count % ITEMS_PER_PAGE;

    if (page_idx >= MAX_PAGES) {
        return false;
    }
    
    if (array[page_idx] == nullptr) {
        array[page_idx] = new T[ITEMS_PER_PAGE];
        if (!array[page_idx]) {
            return false;
        }
        page_count++;
    }
    
    array[page_idx][offset] = value;
    count++; 
    return true;
}

#undef templ 
