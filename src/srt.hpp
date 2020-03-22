#pragma once
#include <string>
#include <vector>

struct Cue {
    int index = 0;
    long long start_ms = 0;
    long long end_ms = 0;
    std::string text;
};

long long parse_time(const std::string& s, bool& ok);
std::string format_time(long long ms);
std::vector<Cue> parse_srt(const std::string& data, std::vector<std::string>& errors);
std::string format_srt(const std::vector<Cue>& cues);
