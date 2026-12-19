#include "audio.h"

#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <vector>

#ifndef NOSOUND
bool playTrack(sf::Music& music, const std::string& filename) {
    static std::unordered_map<const sf::Music*, std::filesystem::path> activeTracks;

    std::vector<std::filesystem::path> musicDirectories = {
        "/usr/share/TheMultiverse/music"
    };

#if defined(__linux__)
    std::error_code error;
    const auto executablePath = std::filesystem::read_symlink("/proc/self/exe", error);
    if (!error) {
        const auto executableDirectory = executablePath.parent_path();
        musicDirectories.push_back(executableDirectory / "../share/TheMultiverse/music");
    }
#endif

#ifdef MULTIVERSE_SOURCE_DIR
    musicDirectories.push_back(
        std::filesystem::path(MULTIVERSE_SOURCE_DIR) / "rsc/music");
#endif
    musicDirectories.push_back(std::filesystem::current_path() / "rsc/music");

    std::filesystem::path trackPath;
    for (const auto& directory : musicDirectories) {
        const auto candidate = directory / filename;
        std::error_code error;
        if (std::filesystem::is_regular_file(candidate, error)) {
            trackPath = candidate;
            break;
        }
    }

    if (trackPath.empty()) {
        music.stop();
        activeTracks.erase(&music);
        std::cerr << "Failed to find audio track: " << filename
                  << " (checked installed, executable-relative, and source music directories)\n";
        return false;
    }

    const auto activeTrack = activeTracks.find(&music);
    if (music.getStatus() == sf::Music::Playing &&
        activeTrack != activeTracks.end() && activeTrack->second == trackPath) {
        return true;
    }

    music.stop();
    if (music.openFromFile(trackPath.string())) {
        activeTracks[&music] = trackPath;
        music.play();
        return true;
    }

    activeTracks.erase(&music);
    std::cerr << "Failed to open audio track: " << trackPath << '\n';
    return false;
}
#else
bool playTrack(sf::Music&, const std::string&) {
    return true;
}
#endif
