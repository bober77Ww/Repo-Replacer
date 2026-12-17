#pragma once
#include <string>
#include <map>

std::string read_file(const std::string& path);

std::map<std::string, std::string> parse_rules(const std::string& text);
