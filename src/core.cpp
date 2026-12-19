#include "core.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>

namespace {
const std::string CURRENT_VERSION = "1.4.5";
}

const std::string& get_version() {
    return CURRENT_VERSION;
}

void clear_screen() {
#if defined(_WIN32)
    if (std::system("cls") != 0) {
        std::cerr << "Failed to clear the console.\n";
    }
#else
    const char* terminal = std::getenv("TERM");
    if (terminal && std::string(terminal) != "dumb" && std::system("clear") == 0) {
        return;
    }
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
#endif
}

std::string lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
    return text;
}
