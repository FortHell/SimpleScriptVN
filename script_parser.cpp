#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <fstream>
#include <cctype>
#include <iostream>

enum class Opcodes : uint16_t {
    NO_OP,
    BG_SET,
    BG_RESIZE,
    BG_SWAP,
    SPRITE_SET,
    SPRITE_HIDE,
    SPRITE_SHOW,
    SPRITE_MOVE,
    SPRITE_STOP,
    ECHO,
    SLEEP,
    SKIP,
    KILL
};

struct Sprite {
    std::string texture, displayName, anchor;
    float x = 0, y = 0;
    bool visible = false;
};

std::unordered_map<std::string, Sprite> sprites;

std::string RmWhitespace(std::string_view str) {
    auto first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return std::string(str.substr(first, str.find_last_not_of(" \t\r\n") - first + 1));
}

int ParseScript(std::string src) {
    std::ifstream file(src);

    if (!file) return -1;

    std::string line;
    bool inUI = false;
    int lineNum = 0;

    while (getline(file, line)) {
        ++lineNum;

        line = RmWhitespace(line);
        if (line.empty()) continue;

        if (line == "ui") {
            if (inUI) return lineNum;
            inUI = true;
        }
        else if (line == "endui") {
            if (!inUI) return lineNum;
            inUI = false;
        }
        else if (inUI) {
            if (line.starts_with("set sprite ")) {
                std::string after = line.substr(11); // Length of command
                size_t asLoc = after.find(" as ");
                if (asLoc == std::string::npos) return lineNum;
                std::string name = after.substr(0, asLoc);
                name = RmWhitespace(name);
                std::string path = after.substr(asLoc + 4);
                path = RmWhitespace(path);
                if (name.empty() || path.empty()) return lineNum;

                std::cout << name << " " << path << "\n";
            }
        }
    }

    if (inUI) return lineNum;
    return 0;
}

int main() {
    std::cout << "Result: " << ParseScript("main.vndev") << "\n";
    return 0;
}