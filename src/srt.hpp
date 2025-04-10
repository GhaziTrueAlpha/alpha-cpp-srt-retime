#pragma once
#include <string>
#include <vector>

struct Cue {
    int index = 0;
    long long start_ms = 0;
    long long end_ms = 0;
    std::string text;
};

struct RetimeOpts {
    long long offset_ms = 0;
    double scale = 1.0;
    long long min_dur_ms = 400;
    long long gap_ms = 40;
};

long long parse_time(const std::string& s, bool& ok);
std::string format_time(long long ms);
std::vector<Cue> parse_srt(const std::string& data, std::vector<std::string>& errors);
std::string format_srt(const std::vector<Cue>& cues);
std::vector<Cue> retime(const std::vector<Cue>& in, const RetimeOpts& o, int& fixed);
std::vector<std::string> validate(const std::vector<Cue>& cues);
