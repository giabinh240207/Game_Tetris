#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>
#include <string>

struct ScoreEntry
{
    int score = 0;
    int lines = 0;
    int difficulty = 0;
    std::int64_t timestamp = 0;
    std::string name = "ANON";
};

class ScoreStore
{
public:
    explicit ScoreStore(std::filesystem::path file = "data/highscores.txt");
    const std::vector<ScoreEntry>& Entries() const { return entries; }
    int Best() const { return entries.empty() ? 0 : entries.front().score; }
    int BestFor(const std::string& name) const;
    std::vector<ScoreEntry> Top(int difficulty = -1) const;
    bool Add(int score, int lines, int difficulty, std::string name);

private:
    std::filesystem::path file;
    std::vector<ScoreEntry> entries;
    void Load();
    bool Save() const;
};
