#include <iostream>
#include "smd_make.h"
#include "main.h"

int main(int, char**){
    std::cout << "Hello, from chambersigngen!\n";

    std::ofstream out = std::ofstream("temp.smd");
    SignInfo info;
    smd_make(info, out);
}
