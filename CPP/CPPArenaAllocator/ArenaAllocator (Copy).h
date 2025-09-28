#include <string>
#include <cassert>
#include <type_traits>
#include <vector>
#include <iostream>

//TODO: store the object pointers in the ObjectDestructor instead of this ugly std::pair thing

class ArenaAllocator {
    public: //TODO: Mark as private(some testing stuff requires this to be public rn)
    void* ____RawAlloc(uint Size);
    uint size;
    template<typename T>
    class ____ObjectDestructor {
        public:
        virtual void Destruct(void* Ptr) {
            reinterpret_cast<T*>(Ptr)->~T();
        }
    };

    private:
    std::string tag;
    char* data; //the arena
    int currentPtr = 0;

    //uses virtual functions, doesn't actually use <int>
    std::vector<std::pair<void*, ____ObjectDestructor<int>*>> pointersToDestructorObjects = std::vector<std::pair<void*, ____ObjectDestructor<int>*>>();

    public:
    ArenaAllocator(int Size, std::string Tag = "this allocator wasn't given a tag");
    ~ArenaAllocator();

    template<typename T, typename... Arguments>
    T* New(Arguments... Args) {
        T* ptr = reinterpret_cast<T*>(____RawAlloc(sizeof(T)));
        if (std::is_trivially_constructible<T, Arguments...>::value) {
            new (ptr) T;
        } else {
            new (ptr) T(std::forward<Arguments>(Args)...);
        }
        if (!std::is_trivially_destructible<T>::value) {
            ____ObjectDestructor<T>* destructorPtr = reinterpret_cast<____ObjectDestructor<T>*>(
                                                        ____RawAlloc(sizeof(____ObjectDestructor<int>)));
            new (destructorPtr) ____ObjectDestructor<T>;
            pointersToDestructorObjects.push_back(
                            std::pair<void*, ____ObjectDestructor<int>*>(std::pair(
                            reinterpret_cast<void*>(ptr),
                            reinterpret_cast<____ObjectDestructor<int>*>(destructorPtr))));
        }

        return ptr;
    }
};

//temp so that vscode actually does error checking on this
/*
#define ARENA_ALLOCATOR_IMPL
*/

#ifdef ARENA_ALLOCATOR_IMPL

ArenaAllocator::ArenaAllocator(int Size, std::string Tag) : tag(Tag), size(Size) {
    data = new char[Size];
}

ArenaAllocator::~ArenaAllocator() {
    for (std::pair<void*, ____ObjectDestructor<int>*> ptr: pointersToDestructorObjects) {
        ptr.second->Destruct(ptr.first);
    }
    
    delete data;
}



void* ArenaAllocator::____RawAlloc(uint Size) {
    int temp = currentPtr;
    currentPtr += Size;
    assert(currentPtr > temp);
    if (currentPtr > size) {
        std::cerr << "An arena allocator with the tag of \"" + tag + "\" has ran out of memory!" << std::endl;
        assert(currentPtr <= size);
    }
    return data + temp;
}

#endif