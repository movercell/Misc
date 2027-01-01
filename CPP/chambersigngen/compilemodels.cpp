#include <format>
#include "smd_premade.h"
#include "main.h"

void smd_make(Configuration& config, SignInfo& sign, std::ostream& out) {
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

void compilemodels(Configuration& config) {
    std::filesystem::path pathtoallfiles = "%temp%/chambersigngen/";
    std::filesystem::create_directory(pathtoallfiles);
    std::string studiomdlpath;
    std::string adaptedgamepath = config.gamepath;

#ifndef _WIN32
    pathtoallfiles = "/tmp/chambersigngen/";
    adaptedgamepath = std::format("Z:{}", (config.gamepath).string());
#endif

    // Find studiomdl.(Only a for statement so that it can break.)
    for (;;) {
        auto path = config.gamebinpath/"studiomdl++.exe";
        if (std::filesystem::exists(path)) {
            studiomdlpath = path;
            break;
        }
        path = config.gamebinpath/"studiomdl.exe";
        if (std::filesystem::exists(path)) {
            studiomdlpath = path;
            break;
        }
        std::cout << "No studiomdl found!";
        std::exit(-1);
    }

    // Create shared files.
    {
        std::ofstream physfile = std::ofstream(pathtoallfiles/"phys.smd");
        physfile << smd_phys;
        std::ofstream animfile = std::ofstream(pathtoallfiles/"anim.smd");
        animfile << smd_idle_anim;
    }

    // Create and compile per-sign files.
    for (auto& sign : config.signs) {
        std::filesystem::path pathtosignfiles = pathtoallfiles/sign.ChamberNumStr;
        std::filesystem::create_directory(pathtosignfiles);

        std::ofstream smdfile = std::ofstream(pathtosignfiles/"sign.smd");
        smd_make(config, sign, smdfile);
        smdfile.close();
        std::ofstream qcfile = std::ofstream(pathtosignfiles/"sign.qc");
        qc_make(config, sign, qcfile);
        qcfile.close();


        // Compilation.
        std::string command;
        std::string adaptedqcpath = pathtosignfiles/"sign.qc";

    #ifndef _WIN32
        command = "wine ";
        adaptedqcpath = std::format("Z:{}", adaptedqcpath);
    #endif

        command = std::format("{}{} -game {} -nop4 {}", command, studiomdlpath, adaptedgamepath, adaptedqcpath);
        std::cout << "Running " << command << std::endl;

        std::system(command.c_str());
    }

    std::filesystem::remove_all(pathtoallfiles);
}