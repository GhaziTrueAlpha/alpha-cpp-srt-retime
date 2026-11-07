#include "srt.hpp"
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

static void usage() {
    std::cerr << "usage: srt-retime <input.srt> [-o output.srt] [--offset MS] [--scale F]\n"
                 "                  [--min-dur MS] [--gap MS] [--check]\n"
                 "exit codes: 0 clean, 1 io/empty, 2 usage, 3 warnings or parse errors\n";
}

static bool parse_ll(const std::string& s, long long& out) {
    try {
        size_t used = 0;
        long long v = std::stoll(s, &used);
        if (used != s.size()) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

static bool parse_double(const std::string& s, double& out) {
    try {
        size_t used = 0;
        double v = std::stod(s, &used);
        if (used != s.size() || !std::isfinite(v)) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

int main(int argc, char** argv) {
    if (argc < 2) { usage(); return 2; }
    std::string in_path;
    std::string out_path;
    RetimeOpts opts;
    bool check_only = false;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto need = [&](const char* flag, std::string& dst) -> bool {
            if (i + 1 >= argc) { std::cerr << flag << " needs a value\n"; return false; }
            dst = argv[++i];
            return true;
        };
        std::string val;
        if (a == "-o" || a == "--output") {
            if (!need("--output", out_path)) return 2;
        } else if (a == "--offset") {
            if (!need("--offset", val)) return 2;
            if (!parse_ll(val, opts.offset_ms)) { std::cerr << "invalid --offset: " << val << "\n"; return 2; }
        } else if (a == "--scale") {
            if (!need("--scale", val)) return 2;
            if (!parse_double(val, opts.scale) || opts.scale <= 0.0) { std::cerr << "--scale must be a positive number\n"; return 2; }
        } else if (a == "--min-dur") {
            if (!need("--min-dur", val)) return 2;
            if (!parse_ll(val, opts.min_dur_ms) || opts.min_dur_ms < 1) { std::cerr << "--min-dur must be at least 1 ms\n"; return 2; }
        } else if (a == "--gap") {
            if (!need("--gap", val)) return 2;
            if (!parse_ll(val, opts.gap_ms) || opts.gap_ms < 0) { std::cerr << "--gap must not be negative\n"; return 2; }
        } else if (a == "--check") {
            check_only = true;
        } else if (a == "-h" || a == "--help") {
            usage();
            return 0;
        } else if (!a.empty() && a[0] == '-') {
            std::cerr << "unknown option: " << a << "\n";
            return 2;
        } else if (in_path.empty()) {
            in_path = a;
        } else {
            std::cerr << "unexpected argument: " << a << "\n";
            return 2;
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
    std::cerr << "cues: " << out.size() << " | adjusted: " << fixed
              << " | span: " << format_time(out.front().start_ms) << " -> " << format_time(out.back().end_ms) << "\n";
    return errors.empty() ? 0 : 3;
}
