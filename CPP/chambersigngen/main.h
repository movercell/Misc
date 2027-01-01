#pragma once

#include <array>
#include <string>
#include <vector>
#include <fstream>

struct SignInfo {
    int ChamberNum = 0;
    std::string ChamberNumStr = "00";
    std::array<bool, 10> LitIcons = []() constexpr -> auto {
        std::array<bool, 10> ret;
        for (bool& val : ret) val = false;
        return ret;
    }();
};

struct configfile {
    int LinesPerBar = 4;
    std::string OutPath = "props_animsigns_custom";
    std::string ModelPrefix = "signage_num";

    std::vector<SignInfo> signs;
};

configfile parseconfig(std::ifstream& in);
void qc_make(configfile& config, SignInfo& sign, std::ostream& out);
void compilemodels(configfile& config);