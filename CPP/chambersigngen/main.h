#pragma once

#include <array>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <iostream>

struct SignInfo {
    int ChamberNum = 0;
    std::string ChamberNumStr = "00";
    std::array<bool, 10> LitIcons = []() constexpr -> auto {
        std::array<bool, 10> ret;
        for (bool& val : ret) val = false;
        return ret;
    }();
};

struct Configuration {
    std::filesystem::path gamebinpath;
    std::filesystem::path gamepath;
    std::filesystem::path configpath;

    int LinesPerBar = 4;
    std::string MaxChambers = "native";
    std::string OutPath = "props_animsigns_custom";
    std::string ModelPrefix = "signage_num";

    std::vector<SignInfo> signs;
};

void parseconfig(Configuration& config, std::ifstream& in);
void qc_make(Configuration& config, SignInfo& sign, std::ostream& out);
void compilemodels(Configuration& config);