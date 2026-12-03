#pragma once
#include <filesystem>
#include <string>

class PlayerProfile {
public:
    static std::string Load(const std::filesystem::path& path = "data/player.txt");
    static bool Save(const std::string& name, const std::filesystem::path& path = "data/player.txt");
    static std::string Normalize(std::string name);
    static bool Matches(const std::string& left, const std::string& right);
};
