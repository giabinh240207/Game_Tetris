#pragma once
#include <array>
#include <filesystem>
#include <string>
#include <raylib.h>

enum class Action { Left, Right, Down, Rotate, Drop, Hold, Pause, RotateLeft, Count };

struct Settings {
    std::array<int, static_cast<int>(Action::Count)> keys = {
        KEY_LEFT, KEY_RIGHT, KEY_DOWN, KEY_UP, KEY_SPACE, KEY_C, KEY_P, KEY_Z
    };
    bool music = true;
    bool effects = true;
    bool shake = true;
    int track = 0;
    float musicVolume = 0.65f;
    float sfxVolume = 0.80f;

    static Settings Load(const std::filesystem::path& file = "data/settings.txt");
    bool Save(const std::filesystem::path& file = "data/settings.txt") const;
    bool Bind(Action action, int key);
    bool IsKeyBound(int key) const;
    static const char* ActionName(Action action);
    static std::string KeyName(int key);
};
