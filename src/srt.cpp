#include "srt.hpp"
#include <cctype>
#include <cstdio>
#include <string>

static std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) ++a;
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}

static bool parse_uint(const std::string& s, size_t pos, size_t len, long long& out) {
    if (len == 0 || pos + len > s.size()) return false;
    long long v = 0;
    for (size_t i = pos; i < pos + len; ++i) {
        if (!std::isdigit((unsigned char)s[i])) return false;
        v = v * 10 + (s[i] - '0');
    }
    out = v;
    return true;
}

long long parse_time(const std::string& raw, bool& ok) {
    ok = false;
    std::string s = trim(raw);
    size_t c1 = s.find(':');
    if (c1 == std::string::npos) return 0;
    size_t c2 = s.find(':', c1 + 1);
    if (c2 == std::string::npos) return 0;
    std::string hs = s.substr(0, c1);
    std::string mns = s.substr(c1 + 1, c2 - c1 - 1);
    std::string rest = s.substr(c2 + 1);
    size_t comma = rest.find_first_of(",.");
    if (comma == std::string::npos) return 0;
    std::string ss = rest.substr(0, comma);
    std::string fs = rest.substr(comma + 1);
    if (hs.empty() || hs.size() > 3 || mns.size() != 2 || ss.size() != 2 || fs.size() != 3) return 0;
    long long h = 0, m = 0, sec = 0, milli = 0;
    for (char ch : hs) {
        if (!std::isdigit((unsigned char)ch)) return 0;
        h = h * 10 + (ch - '0');
    }
    if (!parse_uint(mns, 0, 2, m) || !parse_uint(ss, 0, 2, sec) || !parse_uint(fs, 0, 3, milli)) return 0;
    if (m > 59 || sec > 59) return 0;
    ok = true;
    return ((h * 60 + m) * 60 + sec) * 1000 + milli;
}

std::string format_time(long long ms) {
    if (ms < 0) ms = 0;
    long long milli = ms % 1000;
    ms /= 1000;
    long long sec = ms % 60;
    ms /= 60;
    long long min = ms % 60;
    long long hour = ms / 60;
    char buf[32];
    std::snprintf(buf, sizeof buf, "%02lld:%02lld:%02lld,%03lld", hour, min, sec, milli);
    return std::string(buf);
}
