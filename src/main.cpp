#include "srt.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

static void usage() {
    std::cerr << "usage: srt-retime <input.srt> [-o output.srt] [--offset MS] [--scale F] [--min-dur MS] [--gap MS] [--check]\n";
}

int main(int argc, char** argv) {
    if (argc < 2) { usage(); return 2; }
    std::string in_path, out_path;
    RetimeOpts opts;
    bool check_only = false;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "-o" || a == "--output") {
            if (i + 1 >= argc) { usage(); return 2; }
            out_path = argv[++i];
        } else if (a == "--offset") {
            if (i + 1 >= argc) { usage(); return 2; }
            opts.offset_ms = std::stoll(argv[++i]);
        } else if (a == "--scale") {
            if (i + 1 >= argc) { usage(); return 2; }
            opts.scale = std::stod(argv[++i]);
        } else if (a == "--min-dur") {
            if (i + 1 >= argc) { usage(); return 2; }
            opts.min_dur_ms = std::stoll(argv[++i]);
        } else if (a == "--gap") {
            if (i + 1 >= argc) { usage(); return 2; }
            opts.gap_ms = std::stoll(argv[++i]);
        } else if (a == "--check") {
            check_only = true;
        } else if (a == "-h" || a == "--help") {
            usage();
            return 0;
        } else if (!a.empty() && a[0] == '-') {
            std::cerr << "unknown option: " << a << "\n";
            return 2;
        } else {
            in_path = a;
        }
    }
    if (in_path.empty()) { usage(); return 2; }
    std::ifstream fin(in_path, std::ios::binary);
    if (!fin) { std::cerr << "cannot read " << in_path << "\n"; return 1; }
    std::ostringstream ss;
    ss << fin.rdbuf();
    std::vector<std::string> errors;
    std::vector<Cue> cues = parse_srt(ss.str(), errors);
    for (const std::string& e : errors) std::cerr << "error: " << e << "\n";
    if (cues.empty()) { std::cerr << "no cues parsed\n"; return 1; }
    if (check_only) {
        std::vector<std::string> warns = validate(cues);
        for (const std::string& w : warns) std::cout << "warn: " << w << "\n";
        std::cout << cues.size() << " cues, " << warns.size() << " warning(s)\n";
        return (errors.empty() && warns.empty()) ? 0 : 3;
    }
    int fixed = 0;
    std::vector<Cue> out = retime(cues, opts, fixed);
    std::string rendered = format_srt(out);
    if (out_path.empty()) {
        std::cout << rendered;
    } else {
        std::ofstream fout(out_path, std::ios::binary);
        if (!fout) { std::cerr << "cannot write " << out_path << "\n"; return 1; }
        fout << rendered;
    }
    std::cerr << "cues: " << out.size() << " | shifted: " << opts.offset_ms << "ms | scaled: x" << opts.scale << " | adjusted: " << fixed << "\n";
    return errors.empty() ? 0 : 3;
}
