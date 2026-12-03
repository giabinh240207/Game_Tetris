#include "PlayerProfile.h"
#include <algorithm>
#include <cctype>
#include <fstream>

std::string PlayerProfile::Normalize(std::string name)
{
    name.erase(std::remove_if(name.begin(), name.end(), [](unsigned char c) {
        return !((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                 (c >= '0' && c <= '9') || c == '_' || c == '-');
    }), name.end());
    if (name.size() > 12) name.resize(12);
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return name;
}

bool PlayerProfile::Matches(const std::string& left, const std::string& right)
{
    return !Normalize(left).empty() && Normalize(left) == Normalize(right);
}

std::string PlayerProfile::Load(const std::filesystem::path& path)
{
    std::ifstream input(path);
    std::string name;
    if (!(input >> name) || name != Normalize(name)) return {};
    std::string extra;
    if (input >> extra) return {};
    return name;
}

bool PlayerProfile::Save(const std::string& name, const std::filesystem::path& path)
{
    const std::string normalized = Normalize(name);
    if (normalized.empty()) return false;
    std::error_code error;
    if (!path.parent_path().empty()) std::filesystem::create_directories(path.parent_path(), error);
    if (error) return false;
    std::ofstream output(path, std::ios::trunc);
    if (!output) return false;
    output << normalized << '\n';
    return output.good();
}
