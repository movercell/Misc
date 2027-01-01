#include <iostream>
#include "main.h"

int main(int, char**){
    std::cout << "Hello, from chambersigngen!\n";

    std::ifstream configfilestream = std::ifstream("./tempconfig.cfg");
    configfile config = parseconfig(configfilestream);

    std::ofstream out = std::ofstream("temp.smd");
    SignInfo info;
    smd_make(info, out);
}
