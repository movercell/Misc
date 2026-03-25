#include <cstddef>
#include <sys/mman.h>
#include <unistd.h>

#include <iostream>

static size_t page_size = sysconf(_SC_PAGE_SIZE);
#define GET_NEW_PAGE(amount) mmap(nullptr, page_size * amount, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) 
#define DEALLOCATE_PAGE(ptr, amount) munmap(ptr, page_size * amount);

void* operator new(size_t size) {
    return GET_NEW_PAGE(1);
}

void* operator new[](size_t size) {
    return GET_NEW_PAGE(1);
}


void operator delete(void* ptr) {
    std::cout << "dealloc" << std::endl;
    DEALLOCATE_PAGE(ptr, page_size);
}

void operator delete[](void* ptr) {
    DEALLOCATE_PAGE(ptr, page_size);
}

void operator delete(void* ptr, size_t) {
    std::cout << "dealloc_s" << std::endl;
    DEALLOCATE_PAGE(ptr, 1);
}

void operator delete[](void* ptr, size_t) {
    DEALLOCATE_PAGE(ptr, 1);
}