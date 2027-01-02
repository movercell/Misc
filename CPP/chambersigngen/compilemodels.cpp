#include <span>
#include <cassert>
#include "smd_premade.h"
#include "main.h"

// Prints a generic quad, will print out a newline after itself so be careful.
void smd_printmesh(std::array<float, 2> offsets, std::span<const smd_vertex> vertices, std::string matertial,std::ostream& out) {
    auto streamvertex = [&out, vertices, offsets](int i) -> void {
        smd_vertex vert = vertices[i];
        vert.Position[0] += offsets[0];
        vert.Position[2] += offsets[1];
        
        vert.stream(out);
    };
    assert((vertices.size() % 3) == 0 && "Mesh does not have a multiple of 3 of vertices!");

    for (int tri = 0; tri < vertices.size(); tri += 3) {
        out << matertial << '\n';
        for (int vert = 0; vert < 3; vert++) {
            streamvertex(tri + vert);
        }
    }
}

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

        // Yes this duplicates smd_printquad, this just needed a tiny bit more functionality.
        auto streamvertex = [&out, offset, barwidthratio](int i) -> void {
            smd_vertex vert = smd_bar[i];
            vert.Position[0] = (vert.Position[0] * barwidthratio) + offset + smd_bar_position[0];
            vert.Position[2] += smd_bar_position[1];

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

    // Small numbers.
    {
        std::string small_number_string = sign.ChamberNumStr;
        if (config.MaxChambers != "native") small_number_string = std::format("{}/{}", small_number_string, config.MaxChambers);

        std::array offset = smd_small_number_position;
        for (char character : small_number_string) {
            if (character == '/') {
                smd_printmesh(offset, smd_slash, "awe_total", out);
                offset[0] += smd_slash_width;
                continue;
            }
            int num = character - '0';
            auto mesh = smd_small_number;
            for (auto& vert : mesh) {
                vert.UV[0] = vert.UV[0] == 0.0f ? smd_small_number_uvs[num][0] : smd_small_number_uvs[num][1];
                vert.UV[1] = vert.UV[1] == 0.0f ? smd_small_number_uvs[num][2] : smd_small_number_uvs[num][3];
            }
            smd_printmesh(offset, mesh, "newsignage_back02", out);
            offset[0] += smd_small_number_width;
        }

        // Native max chamber count.
        if (config.MaxChambers == "native") {
            smd_printmesh(offset, smd_native_maxchambers, "awe_total", out);
        }
    }

    // Big numbers.
    {
        std::array<float, 2> offset = {0, 0};
        for (char character : sign.ChamberNumStr) {
            if (character == '1') {
                smd_printmesh(offset, smd_big_number_one, "newsignage_back02", out);
                offset[0] += smd_big_number_width;
                continue;
            }
            int num = character - '0';
            auto mesh = num ? smd_big_number : smd_big_number_zero;
            for (auto& vert : mesh) {
                vert.UV[0] = vert.UV[0] == 0.0f ? smd_big_number_uvs[num][0] : smd_big_number_uvs[num][1];
                vert.UV[1] = vert.UV[1] == 0.0f ? smd_big_number_uvs[num][2] : smd_big_number_uvs[num][3];
            }
            smd_printmesh(offset, mesh, "newsignage_back02", out);
            offset[0] += smd_big_number_width;
        }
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


    // Find studiomdl.
    {
        auto path = config.gamebinpath/"studiomdl++.exe";
        if (std::filesystem::exists(path)) {
            studiomdlpath = path;
            goto studiomdl_found;
        }
        path = config.gamebinpath/"studiomdl.exe";
        if (std::filesystem::exists(path)) {
            studiomdlpath = path;
            goto studiomdl_found;
        }
        std::cout << "No studiomdl(++) found!";
        std::exit(-1);
    }
studiomdl_found:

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

    //std::filesystem::remove_all(pathtoallfiles);
}