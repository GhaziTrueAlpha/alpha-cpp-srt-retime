#include "srt.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: srt-retime <input.srt>\n";
        return 2;
    }
    std::ifstream fin(argv[1], std::ios::binary);
    if (!fin) {
        std::cerr << "cannot read " << argv[1] << "\n";
        return 1;
    }
    std::ostringstream ss;
    ss << fin.rdbuf();
    std::vector<std::string> errors;
    std::vector<Cue> cues = parse_srt(ss.str(), errors);
    for (const std::string& e : errors) std::cerr << "error: " << e << "\n";
    if (cues.empty()) {
        std::cerr << "no cues parsed\n";
        return 1;
    }
    std::cout << format_srt(cues);
    std::cerr << "parsed " << cues.size() << " cue(s)\n";
    return 0;
}
