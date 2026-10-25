#include "../src/srt.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    bool ok = false;
    assert(parse_time("01:02:03,450", ok) == 3723450 && ok);
    assert(format_time(3723450) == "01:02:03,450");
    assert(parse_time("00:61:00,000", ok) == 0 && !ok);

    const std::string doc = "\xEF\xBB\xBF" "1\r\n00:00:01,000 --> 00:00:02,000\r\nHi\r\n\r\n2\r\n00:00:02,050 --> 00:00:03,000 X1:10 X2:20\r\nThere\r\n";
    std::vector<std::string> errs;
    auto cues = parse_srt(doc, errs);
    assert(errs.empty());
    assert(cues.size() == 2);
    assert(cues[0].text == "Hi" && cues[1].text == "There");

    RetimeOpts o;
    o.offset_ms = -1500;
    o.min_dur_ms = 400;
    o.gap_ms = 40;
    int fixed = 0;
    auto moved = retime(cues, o, fixed);
    assert(moved[0].start_ms == 0 && moved[0].end_ms == 500);
    assert(moved[1].start_ms == 550 && moved[1].end_ms == 1500);
    assert(fixed == 0);

    RetimeOpts s;
    s.scale = 2.0;
    int fixed_scale = 0;
    auto scaled = retime(cues, s, fixed_scale);
    assert(scaled[0].start_ms == 1000 && scaled[0].end_ms == 3000);
    assert(scaled[1].start_ms == 3100 && scaled[1].end_ms == 5000);
    assert(fixed_scale == 0);

    auto warnings = validate({{1, 1000, 1500, "a"}, {2, 1400, 1400, "b"}});
    assert(warnings.size() >= 2);

    std::cout << "retime checks passed\n";
    return 0;
}
