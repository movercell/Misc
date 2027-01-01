#include "main.h"

int main(int argc, char** argv){
    if (argc != 4) {
        std::cout << "Improper amount of arguments!";
    }

    Configuration config;
    config.configpath = argv[1];
    config.gamebinpath = argv[2];
    config.gamepath = argv[3];
    std::ifstream configfilestream = std::ifstream(config.configpath);
    parseconfig(config, configfilestream);

    compilemodels(config);
}
