#pragma once
#include <string>
#include <map>

std::string replace_repositories(const std::string& cmake_text, const std::map<std::string, std::string>& rules);