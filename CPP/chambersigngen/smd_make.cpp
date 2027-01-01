#include "smd_make.h"
#include "smd_premade.h"
#include "main.h"

void smd_make(SignInfo& info, std::ostream& out) {
    out << smd_header;

    for (int i = 0; i < 10; i++) {
        bool isLit = info.LitIcons[i];
        
        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t1;
        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t2;
    }

    out << smd_base_data;
    out << smd_end;
}