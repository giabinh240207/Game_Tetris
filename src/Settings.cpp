#include "Settings.h"
#include <fstream>
#include <algorithm>

Settings Settings::Load(const std::filesystem::path& file) {
    Settings result;
    std::ifstream in(file);
    int version = 0;
    if (!(in >> version) || (version != 1 && version != 2)) return result;
    std::array<int, static_cast<int>(Action::Count)> savedKeys;
    int keyCount = version == 1 ? 7 : static_cast<int>(Action::Count);
    for (int i = 0; i < keyCount; ++i) if (!(in >> savedKeys[i])) return Settings{};
    if (version == 1) {
        for (int candidate : {KEY_Z, KEY_X, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_F11, KEY_F12}) {
            bool used = false;
            for (int i = 0; i < keyCount; ++i) if (savedKeys[i] == candidate) used = true;
            if (!used) { savedKeys[static_cast<int>(Action::RotateLeft)] = candidate; break; }
        }
    }
    int music, effects, shake, track;
    if (!(in >> music >> effects >> shake >> track)) return Settings{};
    result.music = music != 0; result.effects = effects != 0; result.shake = shake != 0;
    result.track = std::clamp(track, 0, 1);
    for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
        int key = savedKeys[i];
        for (int j = 0; j < static_cast<int>(Action::Count); ++j)
            if (j != i && savedKeys[j] == key) return Settings{};
        if (key < KEY_SPACE || key > KEY_KB_MENU || key == KEY_ESCAPE || key == KEY_ENTER ||
            key == KEY_F1 || key == KEY_F2 || key == KEY_F3 || key == KEY_F4) return Settings{};
        result.keys[i] = key;
    }
    return result;
}
bool Settings::Save(const std::filesystem::path& file) const {
    std::error_code error;
    std::filesystem::create_directories(file.parent_path(), error);
    if (error) return false;
    std::ofstream out(file, std::ios::trunc);
    if (!out) return false;
    out << 2 << '\n';
    for (int key : keys) out << key << ' ';
    out << '\n' << music << ' ' << effects << ' ' << shake << ' ' << track << '\n';
    return out.good();
}
bool Settings::Bind(Action action, int key) {
    if (key < KEY_SPACE || key > KEY_KB_MENU || key == KEY_ESCAPE || key == KEY_ENTER ||
        key == KEY_F1 || key == KEY_F2 || key == KEY_F3 || key == KEY_F4) return false;
    int index = static_cast<int>(action);
    for (int i = 0; i < static_cast<int>(Action::Count); ++i)
        if (i != index && keys[i] == key) return false;
    keys[index] = key;
    return true;
}
const char* Settings::ActionName(Action action) {
    const char* names[] = {"MOVE LEFT", "MOVE RIGHT", "SOFT DROP", "ROTATE RIGHT", "HARD DROP", "HOLD", "PAUSE", "ROTATE LEFT"};
    return names[static_cast<int>(action)];
}
std::string Settings::KeyName(int key) {
    switch (key) {
    case KEY_LEFT: return "LEFT"; case KEY_RIGHT: return "RIGHT"; case KEY_DOWN: return "DOWN";
    case KEY_UP: return "UP"; case KEY_SPACE: return "SPACE"; case KEY_LEFT_SHIFT: return "L SHIFT";
    case KEY_RIGHT_SHIFT: return "R SHIFT"; case KEY_TAB: return "TAB";
    default: break;
    }
    if (key >= KEY_A && key <= KEY_Z) return std::string(1, char('A' + key - KEY_A));
    if (key >= KEY_ZERO && key <= KEY_NINE) return std::string(1, char('0' + key - KEY_ZERO));
    if (key >= KEY_F1 && key <= KEY_F12) return "F" + std::to_string(key - KEY_F1 + 1);
    return "KEY " + std::to_string(key);
}
