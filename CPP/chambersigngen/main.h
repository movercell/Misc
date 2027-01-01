#pragma once

#include <array>
#include <string>
#include <vector>
#include <fstream>

struct SignInfo {
    int ChamberNum = 0;
    char ChamberNumStr[2] = {'0', '0'};
    std::array<bool, 10> LitIcons = []() constexpr -> auto {
        std::array<bool, 10> ret;
        for (bool& val : ret) val = false;
        return ret;
    }();
};

struct configfile {
    int LinesPerBar = 4;
    std::string OutPath = "props_animsigns_custom/";
    std::string ModelPrefix = "signage_num";

    std::vector<SignInfo> signs;
};

configfile parseconfig(std::ifstream& in);
void smd_make(SignInfo& info, std::ostream& out);