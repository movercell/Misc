#include <string>
#include <cassert>
#include <type_traits>
#include <functional>
#include <iostream>

namespace mem {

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

        void* RawAlloc(uint Size) {
            int temp = currentPtr;
            currentPtr += Size;
            assert(currentPtr > temp);
            if (currentPtr > size) {
                std::cerr << "An arena allocator with the tag of \"" + tag + "\" has ran out of memory!" << std::endl;
                assert(currentPtr <= size);
            }
            return data + temp;
        }


        uint size;
        std::string tag;
        std::byte* data;
        int currentPtr = 0;
        ObjectDestructor* lastDestructor = nullptr;
        
    public:
        ArenaAllocator(int Size, std::string Tag = "This arena was not given a tag.") : tag(Tag), size(Size), data(new std::byte[Size]) {}
        ~ArenaAllocator() { Clear(); }

        template<typename T, typename... Arguments>
        T* New(Arguments... Args) {
            T* obj = std::construct_at(reinterpret_cast<T*>(RawAlloc(sizeof(T))), std::forward<Arguments>(Args)...);

            if constexpr (!std::is_trivially_destructible_v<T>) {
                lastDestructor = std::construct_at(reinterpret_cast<ObjectDestructor*>(RawAlloc(sizeof(ObjectDestructor))),
                                        reinterpret_cast<void*>(obj),
                                        lastDestructor,
                                        [](void* object) { reinterpret_cast<T*>(object)->~T(); });
            }

            return obj;
        }
        void Clear() {
            if (lastDestructor)
                lastDestructor->Destruct();
        
            delete data;
        }

    };

}
