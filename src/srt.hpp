#pragma once
#include <string>

long long parse_time(const std::string& s, bool& ok);
std::string format_time(long long ms);
