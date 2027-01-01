#include "smd_premade.h"
#include "main.h"

void smd_make(Configuration& config, SignInfo& sign, std::ostream& out) {
    out << smd_header;

    // Icons.
    for (int i = 0; i < 10; i++) {
        bool isLit = sign.LitIcons[i];

        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t1;
        out << (isLit ? "\nawe_total\n" : "\nawe_total_grey\n");
        out << smd_icons[i].t2;
    }

    // Bars.
    out << "\n";
    double barwidthratio = config.LinesPerBar / 4.0;
    for (int i = 0; i < sign.ChamberNum; i++) {
        float offset = smd_bar_width * i * barwidthratio;

        auto streamvertex = [&out, offset, barwidthratio](int i) -> void {
            smd_vertex vert = smd_bar[i];
            vert.Position[0] = (vert.Position[0] * barwidthratio) + offset + smd_bar_positions[0];
            vert.Position[2] += smd_bar_positions[1];

            // Only need to move the UV of the right side of the bar.
            // (smd_bar[0] has the left side UV, that's why it's used.)
            if (smd_bar[i].UV[0] > smd_bar[0].UV[0])
                vert.UV[0] = smd_bar[0].UV[0] + smd_bar_U_width * barwidthratio;
            
            vert.stream(out);
        };

        out << "newsignage_back01\n";
        streamvertex(0);
        streamvertex(1);
        streamvertex(2);
        out << "newsignage_back01\n";
        streamvertex(3);
        streamvertex(4);
        streamvertex(5);
    }
    
    out << smd_base_data;
    out << smd_end;
}

#ifndef _WIN32
    #define FILEPATH "/tmp/chambersigngen/"
#else
    #define FILEPATH "%temp%/chambersigngen/"
#endif

void compilemodels(Configuration& config) {
    std::filesystem::path pathtoallfiles = FILEPATH;
    std::filesystem::create_directory(pathtoallfiles);
    std::string studiomdlpath;
    std::string adaptedgamepath = config.gamepath;

#ifndef _WIN32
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

        command = std::format("{}\"{}\" -game \"{}\" -nop4 \"{}\"", command, studiomdlpath, adaptedgamepath, adaptedqcpath);
        std::cout << "Running " << command << std::endl;

        std::system(command.c_str());
    }

    std::filesystem::remove_all(pathtoallfiles);
}