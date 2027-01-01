#pragma once

#include <array>
#include <string>

struct SignInfo {
    int ChamberNum = 0;
    std::array<bool, 10> LitIcons = []() constexpr -> auto {
        std::array<bool, 10> ret;
        for (bool& val : ret) val = false;
        return ret;
    }();
    int LitBars = 0;
};