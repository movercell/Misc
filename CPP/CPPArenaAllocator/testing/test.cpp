#include <iostream>
#include "../ArenaAllocator.h"
#include <array>

class MyClass {
    public:
    int thing = 1;
    /*
    MyClass() {
        thing = 2;
    }*/
    ~MyClass() {
        std::cout << "destructing" << std::endl;
    }
};

int main() {
    mem::ArenaAllocator allocator = mem::ArenaAllocator(sizeof(int) * 60, "allocator");
    std::array<int*, 3> array = std::array<int*, 3>();
    for (int i = 0; i < array.size(); i++) {
        array[i] = reinterpret_cast<int*>(allocator.____RawAlloc(sizeof(int)));
        *array[i] = i;
    }
    
    for (int* number : array) {
        std::cout << *number << std::endl;
    }

    allocator.New<MyClass>();

    std::cout << "hi" << std::endl;
}