#include "main.h"
#include <iostream>
#include <sstream>

void eoferror() {
    std::cout << "Unexpected end of file!";
    exit(-1);
}

#define NEXTARG if (tokens.empty()) eoferror(); \
            token = std::move(tokens.at(0)); \
            tokens.erase(tokens.begin());

configfile parseconfig(std::ifstream& in) {
    if (!in.is_open()) {
        std::cout << "Bad input!";
        exit(-1);
    }

    configfile config;

    // Parse every token.
    std::vector<std::string> tokens;
    {
        std::string line;
        while (std::getline(in, line)) {
            std::istringstream stringstream(line);
            std::string word;

            while (stringstream >> word) {
                tokens.push_back(word);
            }
        }
    }

    while (!tokens.empty()) {
        auto token = std::move(tokens.at(0));
        tokens.erase(tokens.begin());

        if (token == "LinesPerBar") {
            NEXTARG

            config.LinesPerBar = std::stoi(token);
            continue;
        }

        if (token == "OutPath") {
            NEXTARG

            config.OutPath = token;
            continue;
        }

        if (token == "ModelPrefix") {
            NEXTARG

            config.ModelPrefix = token;
            continue;
        }

        if (token == "sign") {
            NEXTARG

            SignInfo sign;
            sign.ChamberNum = std::stoi(token);
            NEXTARG
            while (token != "end") {
                sign.LitIcons[std::stoi(token) - 1] = true;
                NEXTARG
            }

            config.signs.push_back(std::move(sign));
            continue;
        }
    }

    return config;
}