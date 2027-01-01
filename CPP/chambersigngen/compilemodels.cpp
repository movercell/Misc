#include <filesystem>
#include "smd_premade.h"
#include "main.h"

void smd_make(configfile& config, SignInfo& sign, std::ostream& out) {
    out << smd_header;

    for (int i = 0; i < 10; i++) {
        bool isLit = sign.LitIcons[i];

        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t1;
        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t2;
    }

    out << smd_base_data;
    out << smd_end;
}

void compilemodels(configfile& config) {
    std::filesystem::path pathtoallfiles = "/tmp/chambersigngen/";
    std::filesystem::create_directory(pathtoallfiles);
    
    {
        std::ofstream physfile = std::ofstream(pathtoallfiles/"phys.smd");
        physfile << smd_phys;
        std::ofstream animfile = std::ofstream(pathtoallfiles/"anim.smd");
        animfile << smd_idle_anim;
    }

    for (auto& sign : config.signs) {
        std::filesystem::path pathtosignfiles = pathtoallfiles/sign.ChamberNumStr;
        std::filesystem::create_directory(pathtosignfiles);

        std::ofstream smdfile = std::ofstream(pathtosignfiles/"sign.smd");
        smd_make(config, sign, smdfile);
    }

    //std::filesystem::remove_all(pathtoallfiles);
}