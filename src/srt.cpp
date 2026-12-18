#include "srt.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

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

std::vector<Cue> parse_srt(const std::string& data, std::vector<std::string>& errors) {
    std::vector<Cue> cues;
    std::string text = data;
    if (text.size() >= 3 && (unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF)
        text.erase(0, 3);
    std::vector<std::string> lines;
    std::string cur;
    for (char ch : text) {
        if (ch == '\r') continue;
        if (ch == '\n') {
            lines.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) lines.push_back(cur);
    size_t i = 0;
    int block = 0;
    while (i < lines.size()) {
        while (i < lines.size() && trim(lines[i]).empty()) ++i;
        if (i >= lines.size()) break;
        ++block;
        Cue cue;
        cue.index = block;
        const size_t start_line = i + 1;
        std::string first = trim(lines[i]);
        bool numeric = !first.empty();
        for (char ch : first) {
            if (!std::isdigit((unsigned char)ch)) numeric = false;
        }
        if (numeric) {
            cue.index = std::stoi(first);
            ++i;
        }
        if (i >= lines.size() || lines[i].find("-->") == std::string::npos) {
            errors.push_back("line " + std::to_string(start_line) + ": missing timing line for cue " + std::to_string(block));
            while (i < lines.size() && !trim(lines[i]).empty()) ++i;
            continue;
        }
        std::string timing = trim(lines[i++]);
        size_t arrow = timing.find("-->");
        std::string left = timing.substr(0, arrow);
        std::string right = timing.substr(arrow + 3);
        size_t ws = right.find_first_of(" \t");
        if (ws != std::string::npos) right = right.substr(0, ws);
        bool ok1 = false, ok2 = false;
        cue.start_ms = parse_time(left, ok1);
        cue.end_ms = parse_time(right, ok2);
        if (!ok1 || !ok2) {
            errors.push_back("line " + std::to_string(start_line + 1) + ": malformed timecode in cue " + std::to_string(block));
            while (i < lines.size() && !trim(lines[i]).empty()) ++i;
            continue;
        }
        std::string body;
        while (i < lines.size() && !trim(lines[i]).empty()) {
            if (!body.empty()) body += "\n";
            body += lines[i++];
        }
        cue.text = body;
        cues.push_back(cue);
    }
    return cues;
}

std::string format_srt(const std::vector<Cue>& cues) {
    std::string out;
    for (const Cue& c : cues) {
        out += std::to_string(c.index) + "\n";
        out += format_time(c.start_ms) + " --> " + format_time(c.end_ms) + "\n";
        out += c.text + "\n\n";
    }
    return out;
}

std::vector<Cue> retime(const std::vector<Cue>& in, const RetimeOpts& o, int& fixed) {
    fixed = 0;
    std::vector<Cue> out = in;
    if (out.empty()) return out;
    const long long anchor = out.front().start_ms;
    const double scale = (o.scale > 0.0 && std::isfinite(o.scale)) ? o.scale : 1.0;
    for (Cue& c : out) {
        auto xf = [&](long long t) {
            double moved = (double)anchor + (double)(t - anchor) * scale + (double)o.offset_ms;
            long long r = (long long)std::llround(moved);
            return r < 0 ? 0LL : r;
        };
        c.start_ms = xf(c.start_ms);
        c.end_ms = xf(c.end_ms);
    }
    const long long min_dur = std::max(1LL, o.min_dur_ms);
    for (Cue& c : out) {
        if (c.end_ms - c.start_ms < min_dur) {
            c.end_ms = c.start_ms + min_dur;
            ++fixed;
        }
    }
    const long long gap = std::max(0LL, o.gap_ms);
    for (size_t i = 0; i + 1 < out.size(); ++i) {
        Cue& a = out[i];
        Cue& b = out[i + 1];
        if (a.end_ms <= b.start_ms - gap) continue;
        long long limit = b.start_ms - gap;
        if (limit > a.start_ms) {
            a.end_ms = limit;
        } else {
            b.start_ms = a.start_ms + 1;
            if (b.end_ms <= b.start_ms) b.end_ms = b.start_ms + 1;
        }
        ++fixed;
    }
    return out;
}

std::vector<std::string> validate(const std::vector<Cue>& cues) {
    std::vector<std::string> warns;
    for (size_t i = 0; i < cues.size(); ++i) {
        const Cue& c = cues[i];
        if (c.start_ms < 0 || c.end_ms < 0) warns.push_back("cue " + std::to_string(c.index) + ": negative timestamp");
        if (c.end_ms <= c.start_ms) warns.push_back("cue " + std::to_string(c.index) + ": non-positive duration");
        if (i > 0) {
            const Cue& p = cues[i - 1];
            if (c.start_ms < p.start_ms) warns.push_back("cue " + std::to_string(c.index) + ": starts before previous cue");
            if (c.start_ms < p.end_ms) warns.push_back("cue " + std::to_string(c.index) + ": overlaps previous cue by " + std::to_string(p.end_ms - c.start_ms) + " ms");
        }
    }
    return warns;
}
