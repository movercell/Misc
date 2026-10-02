#include <string>
#include <cassert>
#include <type_traits>
#include <functional>
#include <iostream>

namespace mem {

    constexpr size_t ARENAALLOCATOR_MAXIMUM_ALIGNMENT = 32;

    class ArenaAllocator {

        class ObjectDestructor {
            void* Object = nullptr;
            std::function<void(void*)> Destruction;
            ObjectDestructor* Next = nullptr;

        public:
            ObjectDestructor(void* object, ObjectDestructor* next, std::function<void(void*)> destruction) : Object(object), Next(next), Destruction(destruction) {};
            void Destruct() {
                Destruction(Object);

                if (Next) {
                    Next->Destruct();
                }
            }
        };

        void* RawAlloc(size_t Size, size_t Alignment) {
            currentPtr -= Size;
            currentPtr &= ~(Alignment - 1);

            // Because currentPtr will underflow if not enough memory.
            if (currentPtr > size) {
                std::cerr << "An arena allocator with the tag of \"" + tag + "\" has ran out of memory!" << std::endl;
                assert(false);
            }

            return data + currentPtr;
        }


        size_t size;
        std::string tag;
        std::byte* data;
        size_t currentPtr = size; // Because grows downwards.
        ObjectDestructor* lastDestructor = nullptr;
        
    public:
        ArenaAllocator(size_t Size, std::string Tag = "This arena was not given a tag.") : tag(Tag), size(Size), data(new (std::align_val_t(ARENAALLOCATOR_MAXIMUM_ALIGNMENT)) std::byte[Size]) {}
        ~ArenaAllocator() { Clear(); delete data; }

        template<typename T, typename... Arguments>
        T* New(Arguments... Args) {
            static_assert(alignof(T) <= ARENAALLOCATOR_MAXIMUM_ALIGNMENT, "Exceeded the maximum alignment of ArenaAllocator!(Go change ARENAALLOCATOR_MAXIMUM_ALIGNMENT if you really need this.)");

            T* obj = std::construct_at(reinterpret_cast<T*>(RawAlloc(sizeof(T), alignof(T))), std::forward<Arguments>(Args)...);

            if constexpr (!std::is_trivially_destructible_v<T>) {
                lastDestructor = std::construct_at(reinterpret_cast<ObjectDestructor*>(RawAlloc(sizeof(ObjectDestructor), alignof(ObjectDestructor))),
                                        reinterpret_cast<void*>(obj),
                                        lastDestructor,
                                        [](void* object) { reinterpret_cast<T*>(object)->~T(); });
            }

            return obj;
        }
        void Clear() {
            if (lastDestructor)
                lastDestructor->Destruct();
    
            currentPtr = size;
        }

    };

}
