#include <string>
#include <cassert>
#include <type_traits>
#include <vector>
#include <iostream>

namespace mem {

    class ArenaAllocator {
        public: //TODO: Mark as private(some testing stuff requires this to be public rn)
        void* ____RawAlloc(uint Size);
        uint size;
        template<typename T>
        class ____MemorySegment {
            public:
            T* ptr = nullptr;
            uint size = 0;
            bool usesDestruction = true;
            ____MemorySegment(T* Ptr, bool UsesDestruction) : ptr(Ptr), usesDestruction(UsesDestruction) {
                size = sizeof(T); //done here because they all go as the same type and it's held up by being virtual
            };
            virtual void Destruct() {
                reinterpret_cast<T*>(ptr)->~T();
            }
        };


        private:
        std::string tag;
        char* data; //the arena
        int currentPtr = 0;

        //uses virtual functions, doesn't actually use <int>
        std::vector<____MemorySegment<int>*> pointersToSegmentObjects = std::vector<____MemorySegment<int>*>();

        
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

            //TODO: Make RawAlloc add the segments itself(or add a middle-layer function to add them instead)
            bool isNotTriviallyDestructible = !std::is_trivially_destructible<T>::value;
            ____MemorySegment<T>* segmentPtr = reinterpret_cast<____MemorySegment<T>*>(
                                                            ____RawAlloc(sizeof(____MemorySegment<int>)));
            new (segmentPtr) ____MemorySegment<T>(ptr, isNotTriviallyDestructible);
            pointersToSegmentObjects.push_back(reinterpret_cast<____MemorySegment<int>*>(segmentPtr));

            return ptr;
        }
    };

}

//temp so that vscode actually does error checking on this
/*
#define ARENA_ALLOCATOR_IMPL
*/

#ifdef ARENA_ALLOCATOR_IMPL

mem::ArenaAllocator::ArenaAllocator(int Size, std::string Tag) : tag(Tag), size(Size) {
    data = new char[Size];
}

mem::ArenaAllocator::~ArenaAllocator() {
    for (____MemorySegment<int>* ptr: pointersToSegmentObjects) {
        ptr->Destruct();
    }
    
    delete data;
}



void* mem::ArenaAllocator::____RawAlloc(uint Size) {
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