#include <iostream>
#include <array>
#include <memory>

class alignas(32) MyClass {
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
    std::unique_ptr<MyClass> thing = std::make_unique<MyClass>();
    std::cout << thing->thing << std::endl;
    thing.reset();

    std::cout << "hi" << std::endl;
}