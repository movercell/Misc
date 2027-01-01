#include <iostream>
#include "main.h"

int main(int, char**){
    std::cout << "Hello, from chambersigngen!\n";

    std::ifstream configfilestream = std::ifstream("./tempconfig.cfg");
    configfile config = parseconfig(configfilestream);

    compilemodels(config);
}
