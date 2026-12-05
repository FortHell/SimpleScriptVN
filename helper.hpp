#pragma once
#include <string>
#include <vector>

namespace helper {
    std::string readValue(const std::string& fname, const std::string& data);
    std::vector<std::string> readAllValues(const std::string& fname);
    std::vector<std::string> readAllKeys(const std::string& fname);
}