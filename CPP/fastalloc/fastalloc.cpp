#include <cstddef>
#include <cstdint>
#include <sys/mman.h>
#include <unistd.h>

#include <iostream>

#define PAGE_SIZE sysconf(_SC_PAGE_SIZE)
#define GET_NEW_PAGE(amount) mmap(nullptr, PAGE_SIZE * amount, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) 
#define DEALLOCATE_PAGE(ptr, amount) munmap(ptr, PAGE_SIZE * amount);

struct PageHeader {
    uint32_t MagicNumber;
    union {
        uint32_t PageAmount;
        uint32_t AmountOfAllocations;
    };
};

// Little-endian 'LOBJ'
#define LARGE_OBJECT_MAGIC_NUMBER (uint32_t)(('J'<<24)+('B'<<16)+('O'<<8)+'L')



inline static void* __attribute__((always_inline)) mallocimpl(size_t size, size_t Alignment) {
    void* result;

    if (true) { // For large objects(temp for always)
        // This is space for the header
        size_t offset = std::max(sizeof(PageHeader), Alignment);
        
        int PageAmount = (size + offset) / PAGE_SIZE;
        if ((size + offset) % PAGE_SIZE) PageAmount++;
        result = GET_NEW_PAGE(PageAmount);

        PageHeader* header = reinterpret_cast<PageHeader*>(result);
        header->MagicNumber = LARGE_OBJECT_MAGIC_NUMBER;
        header->PageAmount = PageAmount;

        result = reinterpret_cast<void*>((char*)result + offset);
        
        return result;
    }
}

inline static void __attribute__((always_inline)) freeimpl(void* ptr) {
    PageHeader* PagePtr = (PageHeader*)((intptr_t)ptr & ~(PAGE_SIZE - 1));
    if (PagePtr->MagicNumber == LARGE_OBJECT_MAGIC_NUMBER){
        DEALLOCATE_PAGE(PagePtr, PagePtr->PageAmount);
        return;
    }
}







void* operator new(size_t size) {
    return mallocimpl(size, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}

void* operator new[](size_t size) {
    return mallocimpl(size, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}

void* operator new(size_t size, std::align_val_t Alignment) {
    return mallocimpl(size, (size_t)Alignment);
}

void* operator new[](size_t size, std::align_val_t Alignment) {
    return mallocimpl(size, (size_t)Alignment);
}

void* operator new(size_t size, const std::nothrow_t& tag) noexcept {
    return mallocimpl(size, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}

void* operator new[](size_t size, const std::nothrow_t& tag) noexcept {
    return mallocimpl(size, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}

void* operator new(size_t size, std::align_val_t Alignment, const std::nothrow_t& tag) noexcept {
    return mallocimpl(size, (size_t)Alignment);
}

void* operator new[](size_t size, std::align_val_t Alignment, const std::nothrow_t& tag) noexcept {
    return mallocimpl(size, (size_t)Alignment);
}





void operator delete( void* ptr ) noexcept{
    freeimpl(ptr);
}

void operator delete[]( void* ptr ) noexcept{
    freeimpl(ptr);
}
	
void operator delete( void* ptr, std::align_val_t al ) noexcept{
    freeimpl(ptr);
}

void operator delete[]( void* ptr, std::align_val_t al ) noexcept{
    freeimpl(ptr);
}

void operator delete( void* ptr, std::size_t sz ) noexcept {
    freeimpl(ptr);
}

void operator delete[]( void* ptr, std::size_t sz ) noexcept {
    freeimpl(ptr);
}

void operator delete( void* ptr, std::size_t sz, std::align_val_t al ) noexcept {
    freeimpl(ptr);
}

void operator delete[]( void* ptr, std::size_t sz, std::align_val_t al ) noexcept {
    freeimpl(ptr);
}

void operator delete( void* ptr, const std::nothrow_t& tag ) noexcept {
    freeimpl(ptr);
}

void operator delete[]( void* ptr, const std::nothrow_t& tag ) noexcept {
    freeimpl(ptr);
}
	
void operator delete( void* ptr, std::align_val_t al, const std::nothrow_t& tag ) noexcept {
    freeimpl(ptr);
}

void operator delete[]( void* ptr, std::align_val_t al, const std::nothrow_t& tag ) noexcept {
    freeimpl(ptr);
}