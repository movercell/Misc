#include "main.h"
#include <sstream>

void eoferror() {
    std::cout << "Unexpected end of file!";
    std::exit(-1);
}

static bool isstringalphanum(std::string& str) {
    for (char c : str) {
        if (!std::isalnum(c)) return false;
    }
    return true;
}

#define NEXTARG if (tokens.empty()) eoferror(); \
            token = std::move(tokens.at(0)); \
            tokens.erase(tokens.begin());

void parseconfig(Configuration& config, std::ifstream& in) {
    if (!in.is_open()) {
        std::cout << "Bad input!";
        exit(-1);
    }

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
            if (config.LinesPerBar > 4) {
                std::cout << "LinesPerBar must be no more than 4.";
                std::exit(-1);
            }
            if (config.LinesPerBar < 0) {
                std::cout << "LinesPerBar must be at least 1.";
                std::exit(-1);
            }
            continue;
        }

        if (token == "MaxChambers") {
            NEXTARG

            config.MaxChambers = token;
            if (token != "native" && !isstringalphanum(token)) {
                std::cout << "MaxChambers is not valid!";
                std::exit(-1);
            }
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
            if (!isstringalphanum(token)) {
                std::cout << "Sign label is not valid!!";
                std::exit(-1);
            }
            sign.ChamberNum = std::stoi(token);
            sign.ChamberNumStr = token;
            NEXTARG
            while (token != "end") {
                if (!isstringalphanum(token)) {
                    std::cout << "Sign icon index is not valid!!";
                    std::exit(-1);
                }
                sign.LitIcons[std::stoi(token) - 1] = true;
                NEXTARG
            }

            config.signs.push_back(std::move(sign));
            continue;
        }
    }
}