#include "ScoreStore.h"
#include "PlayerProfile.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <map>

namespace
{
constexpr std::size_t MAX_ENTRIES = 10;

void SortAndTrim(std::vector<ScoreEntry>& entries)
{
    std::sort(entries.begin(), entries.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.timestamp > b.timestamp;
    });
    std::map<std::pair<int, std::string>, int> counts;
    entries.erase(std::remove_if(entries.begin(), entries.end(), [&](const ScoreEntry& item) {
        return ++counts[{item.difficulty, PlayerProfile::Normalize(item.name)}] >
               static_cast<int>(MAX_ENTRIES);
    }), entries.end());
}
}

ScoreStore::ScoreStore(std::filesystem::path path) : file(std::move(path))
{
    Load();
}

void ScoreStore::Load()
{
    entries.clear();
    std::ifstream input(file);
    std::string line;
    while (std::getline(input, line))
    {
        std::istringstream row(line);
        ScoreEntry entry;
        std::string extra;
        if (row >> entry.score >> entry.lines >> entry.difficulty >> entry.timestamp &&
            entry.score > 0 && entry.lines >= 0 &&
            entry.difficulty >= 0 && entry.difficulty <= 2 && entry.timestamp > 0)
        {
            if (row >> extra) entry.name = extra;
            if (row >> extra) continue;
            if (entry.name.size() > 12 ||
                std::any_of(entry.name.begin(), entry.name.end(), [](unsigned char c) {
                    return !((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                             (c >= '0' && c <= '9') || c == '_' || c == '-');
                })) continue;
            entries.push_back(entry);
        }
    }
    SortAndTrim(entries);
}

std::vector<ScoreEntry> ScoreStore::Top(int difficulty) const
{
    std::vector<ScoreEntry> result;
    for (const auto& entry : entries)
        if (difficulty == -1 || entry.difficulty == difficulty)
        {
            result.push_back(entry);
            if (result.size() == MAX_ENTRIES) break;
        }
    return result;
}

int ScoreStore::BestFor(const std::string& name) const
{
    for (const auto& entry : entries)
        if (PlayerProfile::Matches(entry.name, name)) return entry.score;
    return 0;
}

bool ScoreStore::Add(int score, int lines, int difficulty, std::string name)
{
    if (score <= 0 || lines < 0 || difficulty < 0 || difficulty > 2) return false;
    name = PlayerProfile::Normalize(name);
    if (name.empty()) return false;
    entries.push_back({score, lines, difficulty, static_cast<std::int64_t>(std::time(nullptr)), name});
    SortAndTrim(entries);
    if (Save()) return true;
    Load();
    return false;
}

bool ScoreStore::Save() const
{
    std::error_code error;
    std::filesystem::create_directories(file.parent_path(), error);
    if (error) return false;
    std::ofstream output(file, std::ios::trunc);
    if (!output) return false;
    for (const ScoreEntry& entry : entries)
        output << entry.score << '\t' << entry.lines << '\t' << entry.difficulty
               << '\t' << entry.timestamp << '\t' << entry.name << '\n';
    output.flush();
    return output.good();
}
