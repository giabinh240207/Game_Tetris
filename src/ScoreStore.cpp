#include "ScoreStore.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace
{
constexpr std::size_t MAX_ENTRIES = 10;

void SortAndTrim(std::vector<ScoreEntry>& entries)
{
    std::sort(entries.begin(), entries.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.timestamp > b.timestamp;
    });
    if (entries.size() > MAX_ENTRIES) entries.resize(MAX_ENTRIES);
}
}

ScoreStore::ScoreStore(std::filesystem::path path) : file(std::move(path))
{
    Load();
}

void ScoreStore::Load()
{
    std::ifstream input(file);
    std::string line;
    while (std::getline(input, line))
    {
        std::istringstream row(line);
        ScoreEntry entry;
        std::string extra;
        if (row >> entry.score >> entry.lines >> entry.difficulty >> entry.timestamp &&
            !(row >> extra) && entry.score > 0 && entry.lines >= 0 &&
            entry.difficulty >= 0 && entry.difficulty <= 2 && entry.timestamp > 0)
            entries.push_back(entry);
    }
    SortAndTrim(entries);
}

bool ScoreStore::Add(int score, int lines, int difficulty)
{
    if (score <= 0 || lines < 0 || difficulty < 0 || difficulty > 2) return false;
    entries.push_back({score, lines, difficulty, static_cast<std::int64_t>(std::time(nullptr))});
    SortAndTrim(entries);
    return Save();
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
               << '\t' << entry.timestamp << '\n';
    output.flush();
    return output.good();
}
