#include <iostream>
#include "../ArenaAllocator.h"
#include <array>

class alignas(8) MyClass {
    public:
    int thing = 1;
    
    MyClass(int a) {
        thing = a;
    }
    ~MyClass() {
        std::cout << "destructing " << thing << std::endl;
    }
};

int main() {
    mem::ArenaAllocator allocator = mem::ArenaAllocator(512, "allocator");
    std::array<int*, 3> array = std::array<int*, 3>();
    for (int i = 0; i < array.size(); i++) {
        array[i] = allocator.New<int>();
        *array[i] = i;
    }
    
    for (int* number : array) {
        std::cout << *number << std::endl;
    }

    MyClass* hia = allocator.New<MyClass>(3);
    MyClass* hia2 = allocator.New<MyClass>(7);
    MyClass* hia3 = allocator.New<MyClass>(255);

    MyClass* hiaaaaa = allocator.NewArray<MyClass>(4, 55);

    std::cout << "hi" << std::endl;
}