#include "UIManager.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include "PlayerProfile.h"
#include "colors.h"

namespace {
// Main Menu Layout
constexpr Rectangle MAIN_BTN_SOLO   = {250.0f, 256.0f, 360.0f, 62.0f};
constexpr Rectangle MAIN_BTN_FRIEND = {250.0f, 334.0f, 360.0f, 62.0f};
constexpr Rectangle MAIN_BTN_AI     = {250.0f, 412.0f, 360.0f, 62.0f};

constexpr Rectangle MAIN_BTN_SCORES   = {28.0f, 604.0f, 206.0f, 48.0f};
constexpr Rectangle MAIN_CHIP_PROFILE = {28.0f, 24.0f, 236.0f, 44.0f};

constexpr Rectangle MAIN_ICON_SOUND    = {662.0f, 24.0f, 48.0f, 48.0f};
constexpr Rectangle MAIN_ICON_GUIDE    = {722.0f, 24.0f, 48.0f, 48.0f};
constexpr Rectangle MAIN_ICON_SETTINGS = {782.0f, 24.0f, 48.0f, 48.0f};

// Solo Difficulty Screen Layout
constexpr Rectangle DIFF_CARD_0 = {200.0f, 198.0f, 460.0f, 92.0f};
constexpr Rectangle DIFF_CARD_1 = {200.0f, 308.0f, 460.0f, 92.0f};
constexpr Rectangle DIFF_CARD_2 = {200.0f, 418.0f, 460.0f, 92.0f};
constexpr Rectangle COMMON_BACK_BTN = {310.0f, 594.0f, 240.0f, 52.0f};

// Gameplay HUD Buttons
constexpr Rectangle HUD_BTN_PAUSE = {44.0f, 578.0f, 88.0f, 44.0f};
constexpr Rectangle HUD_BTN_SOUND = {140.0f, 578.0f, 44.0f, 44.0f};
constexpr Rectangle HUD_BTN_FX    = {192.0f, 578.0f, 44.0f, 44.0f};

// Pause Modal Buttons
constexpr Rectangle PAUSE_BTN_0 = {290.0f, 238.0f, 280.0f, 52.0f};
constexpr Rectangle PAUSE_BTN_1 = {290.0f, 302.0f, 280.0f, 52.0f};
constexpr Rectangle PAUSE_BTN_2 = {290.0f, 366.0f, 280.0f, 52.0f};
constexpr Rectangle PAUSE_BTN_3 = {290.0f, 430.0f, 280.0f, 52.0f};

// Game Over Modal Buttons
constexpr Rectangle OVER_BTN_RETRY = {280.0f, 412.0f, 300.0f, 56.0f};
constexpr Rectangle OVER_BTN_MENU  = {280.0f, 482.0f, 300.0f, 56.0f};

// Settings Layout
constexpr Rectangle SETTINGS_TAB_AUDIO = {150.0f, 96.0f, 270.0f, 42.0f};
constexpr Rectangle SETTINGS_TAB_KEYS  = {440.0f, 96.0f, 270.0f, 42.0f};
constexpr Rectangle SETTINGS_RESET_KEYS = {280.0f, 534.0f, 300.0f, 42.0f};

// Guide Layout
constexpr Rectangle GUIDE_TAB_INFO = {160.0f, 88.0f, 260.0f, 40.0f};
constexpr Rectangle GUIDE_TAB_DEMO = {440.0f, 88.0f, 260.0f, 40.0f};
constexpr Rectangle GUIDE_DEMO_BACK_BTN = {488.0f, 594.0f, 240.0f, 52.0f};

Rectangle DifficultyCardRect(int index) {
    if (index == 0) return DIFF_CARD_0;
    if (index == 1) return DIFF_CARD_1;
    return DIFF_CARD_2;
}

Rectangle SettingsAudioRowRect(int row) {
    return {120.0f, 166.0f + static_cast<float>(row) * 64.0f, 620.0f, 52.0f};
}

Rectangle SettingsVolumeBarRect(int row) {
    Rectangle r = SettingsAudioRowRect(row);
    return {r.x + 316.0f, r.y + 12.0f, 220.0f, 28.0f};
}

Rectangle SettingsKeyRowRect(int index) {
    int col = index / 4;
    int row = index % 4;
    return {86.0f + static_cast<float>(col) * 352.0f, 168.0f + static_cast<float>(row) * 82.0f, 336.0f, 66.0f};
}

Rectangle GuideDemoChoiceRect(int index) {
    return {420.0f + static_cast<float>((index % 2) * 194), 156.0f + static_cast<float>((index / 2) * 52), 182.0f, 42.0f};
}

Rectangle ScoreFilterTabRect(int index) {
    return {130.0f + static_cast<float>(index) * 154.0f, 108.0f, 142.0f, 40.0f};
}
}  // namespace

UIManager::UIManager(Game& gameRef, AssetManager& assetsRef, ScoreStore& scoresRef)
    : game(gameRef), assets(assetsRef), scores(scoresRef) {
    Settings loaded = Settings::Load();
    game.SetSettings(loaded);
    game.SetMusicTrack(loaded.track);
    game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
    PauseMusicStream(game.music);

    profileName = PlayerProfile::Load();
    if (profileName.empty()) {
        profileName = "PLAYER1";
        PlayerProfile::Save(profileName);
    }
}

bool UIManager::EventTriggered(double interval) {
    double now = GetTime();
    if (now - lastDropUpdateTime >= interval) {
        lastDropUpdateTime = now;
        return true;
    }
    return false;
}

const char* UIManager::DifficultyLabel(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return "EASY";
        case Difficulty::Normal: return "MEDIUM";
        case Difficulty::Hard: return "HARD";
    }
    return "EASY";
}

const char* UIManager::DifficultySubtitle(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return "SLOW DROP  -  0.45S / STEP";
        case Difficulty::Normal: return "BALANCED   -  0.25S / STEP";
        case Difficulty::Hard: return "FAST DROP  -  0.10S / STEP";
    }
    return "";
}

Color UIManager::DifficultyColor(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return UI::ACCENT_GREEN;
        case Difficulty::Normal: return UI::ACCENT_GOLD;
        case Difficulty::Hard: return UI::ACCENT_RED;
    }
    return UI::ACCENT_CYAN;
}

void UIManager::StartSoloGame(Difficulty diff) {
    preGameBestScore = scores.BestFor(profileName);
    newRecordAchieved = false;
    scoreSaveFailed = false;

    game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
    game.StartNewGame(diff);
    if (game.settings.music) {
        ResumeMusicStream(game.music);
    } else {
        PauseMusicStream(game.music);
    }
    lastDropUpdateTime = GetTime();
    state = ScreenState::Playing;
}

void UIManager::OpenSettingsFrom(ScreenState origin) {
    settingsOrigin = origin;
    capturingKeyIndex = -1;
    settingsRow = 0;
    settingsNotice.clear();
    game.OpenMenu();
    state = ScreenState::Settings;
}

void UIManager::ToggleMasterAudio() {
    Settings s = game.settings;
    bool currentlyAudible = s.music || s.effects;
    s.music = !currentlyAudible;
    s.effects = !currentlyAudible;
    game.SetSettings(s);
    s.Save();
    if (state == ScreenState::Playing && !game.paused && !game.gameOver) {
        if (s.music) ResumeMusicStream(game.music);
        else PauseMusicStream(game.music);
    }
}

void UIManager::Update() {
    UpdateMusicStream(game.music);

    Vector2 mouse = GetMousePosition();
    bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    switch (state) {
        case ScreenState::MainMenu:
            UpdateMainMenu(mouse, clicked);
            break;
        case ScreenState::SoloDifficulty:
            UpdateSoloDifficulty(mouse, clicked);
            break;
        case ScreenState::Playing:
            UpdatePlaying(mouse, clicked);
            break;
        case ScreenState::Paused:
            UpdatePaused(mouse, clicked);
            break;
        case ScreenState::GameOver:
            UpdateGameOver(mouse, clicked);
            break;
        case ScreenState::Settings:
            UpdateSettings(mouse, clicked);
            break;
        case ScreenState::HowToPlay:
            UpdateHowToPlay(mouse, clicked);
            break;
        case ScreenState::VsFriend:
        case ScreenState::VsAi:
            UpdateComingSoonMode(mouse, clicked);
            break;
        case ScreenState::HighScores:
            UpdateHighScores(mouse, clicked);
            break;
    }
}

void UIManager::UpdateMainMenu(Vector2 mouse, bool clicked) {
    if (editingProfile) {
        int ch = GetCharPressed();
        while (ch != 0) {
            if (profileDraft.size() < 12 &&
                ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                 (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
                profileDraft += static_cast<char>(std::toupper(ch));
            }
            ch = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !profileDraft.empty()) {
            profileDraft.pop_back();
        }
        if (IsKeyPressed(KEY_ENTER) || (clicked && !CheckCollisionPointRec(mouse, MAIN_CHIP_PROFILE))) {
            std::string normalized = PlayerProfile::Normalize(profileDraft);
            if (!normalized.empty() && PlayerProfile::Save(normalized)) {
                profileName = normalized;
            }
            editingProfile = false;
            game.Click();
        } else if (IsKeyPressed(KEY_ESCAPE)) {
            editingProfile = false;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        shouldExit = true;
        return;
    }

    // Keyboard navigation
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        mainMenuIndex = (mainMenuIndex + 2) % 3;
        game.Click();
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        mainMenuIndex = (mainMenuIndex + 1) % 3;
        game.Click();
    }

    const Rectangle modeButtons[3] = {MAIN_BTN_SOLO, MAIN_BTN_FRIEND, MAIN_BTN_AI};
    for (int i = 0; i < 3; ++i) {
        if (CheckCollisionPointRec(mouse, modeButtons[i])) {
            mainMenuIndex = i;
            if (clicked) {
                game.Click();
                if (i == 0) {
                    difficultyIndex = static_cast<int>(game.GetDifficulty());
                    game.OpenMenu();
                    state = ScreenState::SoloDifficulty;
                } else if (i == 1) {
                    game.OpenMenu();
                    state = ScreenState::VsFriend;
                } else {
                    game.OpenMenu();
                    state = ScreenState::VsAi;
                }
                return;
            }
        }
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        game.OpenMenu();
        if (mainMenuIndex == 0) {
            difficultyIndex = static_cast<int>(game.GetDifficulty());
            state = ScreenState::SoloDifficulty;
        } else if (mainMenuIndex == 1) {
            state = ScreenState::VsFriend;
        } else {
            state = ScreenState::VsAi;
        }
        return;
    }

    if (clicked) {
        if (CheckCollisionPointRec(mouse, MAIN_ICON_SETTINGS)) {
            OpenSettingsFrom(ScreenState::MainMenu);
            return;
        }
        if (CheckCollisionPointRec(mouse, MAIN_ICON_GUIDE)) {
            guideTab = 0;
            game.OpenMenu();
            state = ScreenState::HowToPlay;
            return;
        }
        if (CheckCollisionPointRec(mouse, MAIN_ICON_SOUND)) {
            ToggleMasterAudio();
            game.Click();
            return;
        }
        if (CheckCollisionPointRec(mouse, MAIN_BTN_SCORES)) {
            scoreFilter = -1;
            game.OpenMenu();
            state = ScreenState::HighScores;
            return;
        }
        if (CheckCollisionPointRec(mouse, MAIN_CHIP_PROFILE)) {
            editingProfile = true;
            profileDraft = profileName;
            game.Click();
            return;
        }
    }
}

void UIManager::UpdateSoloDifficulty(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) ||
        (clicked && CheckCollisionPointRec(mouse, COMMON_BACK_BTN))) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        difficultyIndex = (difficultyIndex + 2) % 3;
        game.Click();
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        difficultyIndex = (difficultyIndex + 1) % 3;
        game.Click();
    }
    if (IsKeyPressed(KEY_ONE)) difficultyIndex = 0;
    if (IsKeyPressed(KEY_TWO)) difficultyIndex = 1;
    if (IsKeyPressed(KEY_THREE)) difficultyIndex = 2;

    for (int i = 0; i < 3; ++i) {
        Rectangle card = DifficultyCardRect(i);
        if (CheckCollisionPointRec(mouse, card)) {
            difficultyIndex = i;
            if (clicked) {
                game.Click();
                StartSoloGame(static_cast<Difficulty>(i));
                return;
            }
        }
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        game.Click();
        StartSoloGame(static_cast<Difficulty>(difficultyIndex));
    }
}

void UIManager::UpdatePlaying(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_F4) || (clicked && CheckCollisionPointRec(mouse, HUD_BTN_FX))) {
        game.CycleLightningColorMode();
        game.Click();
    }
    if (clicked && CheckCollisionPointRec(mouse, HUD_BTN_SOUND)) {
        ToggleMasterAudio();
        game.Click();
    }

    bool pauseKey = IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1) ||
                    IsKeyPressed(game.settings.keys[static_cast<int>(Action::Pause)]);
    if (pauseKey || (clicked && CheckCollisionPointRec(mouse, HUD_BTN_PAUSE))) {
        game.TogglePause();
        if (game.paused) {
            pauseMenuIndex = 0;
            game.OpenMenu();
            state = ScreenState::Paused;
            return;
        }
    }

    if (IsKeyPressed(KEY_F2)) {
        PauseMusicStream(game.music);
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    bool hardDropPressed = IsKeyPressed(game.settings.keys[static_cast<int>(Action::Drop)]);
    game.HandleInput();

    if (hardDropPressed || game.holdActivated) {
        lastDropUpdateTime = GetTime();
    } else if (EventTriggered(game.GetDropInterval())) {
        game.MoveBlockDown();
    }

    game.UpdateLockDelay();

    if (game.gameOver) {
        PauseMusicStream(game.music);
        game.OpenMenu();
        newRecordAchieved = game.score > preGameBestScore && game.score > 0;
        if (game.score > 0) {
            scoreSaveFailed = !scores.Add(game.score, game.GetLinesCleared(),
                                          static_cast<int>(game.GetDifficulty()), profileName);
        }
        gameOverIndex = 0;
        state = ScreenState::GameOver;
    }
}

void UIManager::UpdatePaused(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1) ||
        IsKeyPressed(game.settings.keys[static_cast<int>(Action::Pause)])) {
        game.TogglePause();
        lastDropUpdateTime = GetTime();
        state = ScreenState::Playing;
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        pauseMenuIndex = (pauseMenuIndex + 3) % 4;
        game.Click();
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        pauseMenuIndex = (pauseMenuIndex + 1) % 4;
        game.Click();
    }

    const Rectangle buttons[4] = {PAUSE_BTN_0, PAUSE_BTN_1, PAUSE_BTN_2, PAUSE_BTN_3};
    int triggered = -1;
    for (int i = 0; i < 4; ++i) {
        if (CheckCollisionPointRec(mouse, buttons[i])) {
            pauseMenuIndex = i;
            if (clicked) triggered = i;
        }
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = pauseMenuIndex;
    }

    if (triggered == 0) {
        game.Click();
        game.TogglePause();
        lastDropUpdateTime = GetTime();
        state = ScreenState::Playing;
    } else if (triggered == 1) {
        game.Click();
        StartSoloGame(game.GetDifficulty());
    } else if (triggered == 2) {
        OpenSettingsFrom(ScreenState::Paused);
    } else if (triggered == 3) {
        PauseMusicStream(game.music);
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::UpdateGameOver(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) ||
        IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        gameOverIndex = 1 - gameOverIndex;
        game.Click();
    }

    int triggered = -1;
    if (CheckCollisionPointRec(mouse, OVER_BTN_RETRY)) {
        gameOverIndex = 0;
        if (clicked) triggered = 0;
    } else if (CheckCollisionPointRec(mouse, OVER_BTN_MENU)) {
        gameOverIndex = 1;
        if (clicked) triggered = 1;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = gameOverIndex;
    }

    if (triggered == 0) {
        game.Click();
        StartSoloGame(game.GetDifficulty());
    } else if (triggered == 1) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::UpdateSettings(Vector2 mouse, bool clicked) {
    if (capturingKeyIndex >= 0) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            capturingKeyIndex = -1;
            settingsNotice = "BINDING CANCELLED";
            return;
        }
        int key = GetKeyPressed();
        if (key != 0) {
            Settings updated = game.settings;
            if (updated.Bind(static_cast<Action>(capturingKeyIndex), key)) {
                game.SetSettings(updated);
                updated.Save();
                settingsNotice = "KEY UPDATED";
                game.Click();
            } else {
                settingsNotice = "KEY RESERVED OR ALREADY IN USE";
            }
            capturingKeyIndex = -1;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE) || (clicked && CheckCollisionPointRec(mouse, COMMON_BACK_BTN))) {
        game.OpenMenu();
        state = settingsOrigin;
        return;
    }

    if (IsKeyPressed(KEY_TAB)) {
        settingsTab = 1 - settingsTab;
        settingsNotice.clear();
        game.Click();
    }
    if (clicked && CheckCollisionPointRec(mouse, SETTINGS_TAB_AUDIO)) {
        settingsTab = 0;
        settingsNotice.clear();
        game.Click();
    } else if (clicked && CheckCollisionPointRec(mouse, SETTINGS_TAB_KEYS)) {
        settingsTab = 1;
        settingsNotice.clear();
        game.Click();
    }

    Settings s = game.settings;
    bool changed = false;

    if (settingsTab == 0) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            settingsRow = (settingsRow + 5) % 6;
            game.Click();
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            settingsRow = (settingsRow + 1) % 6;
            game.Click();
        }

        for (int r = 0; r < 6; ++r) {
            if (CheckCollisionPointRec(mouse, SettingsAudioRowRect(r))) {
                settingsRow = r;
            }
        }

        // Mouse drag/click on volume sliders (rows 1 and 3)
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            Rectangle bgmBar = SettingsVolumeBarRect(1);
            if (CheckCollisionPointRec(mouse, bgmBar)) {
                float ratio = std::clamp((mouse.x - bgmBar.x) / bgmBar.width, 0.0f, 1.0f);
                s.musicVolume = std::round(ratio * 20.0f) / 20.0f;
                if (s.musicVolume > 0.0f) s.music = true;
                changed = true;
            }
            Rectangle sfxBar = SettingsVolumeBarRect(3);
            if (CheckCollisionPointRec(mouse, sfxBar)) {
                float ratio = std::clamp((mouse.x - sfxBar.x) / sfxBar.width, 0.0f, 1.0f);
                s.sfxVolume = std::round(ratio * 20.0f) / 20.0f;
                if (s.sfxVolume > 0.0f) s.effects = true;
                changed = true;
            }
        }

        int stepDir = 0;
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) stepDir = -1;
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) stepDir = 1;
        bool toggleRow = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);

        if (clicked) {
            for (int r : {0, 2, 4, 5}) {
                if (CheckCollisionPointRec(mouse, SettingsAudioRowRect(r))) {
                    settingsRow = r;
                    toggleRow = true;
                }
            }
        }

        if (settingsRow == 0 && (toggleRow || stepDir != 0)) {
            s.music = !s.music;
            changed = true;
        } else if (settingsRow == 1 && stepDir != 0) {
            s.musicVolume = std::clamp(s.musicVolume + stepDir * 0.10f, 0.0f, 1.0f);
            changed = true;
        } else if (settingsRow == 2 && (toggleRow || stepDir != 0)) {
            s.effects = !s.effects;
            changed = true;
        } else if (settingsRow == 3 && stepDir != 0) {
            s.sfxVolume = std::clamp(s.sfxVolume + stepDir * 0.10f, 0.0f, 1.0f);
            changed = true;
        } else if (settingsRow == 4 && (toggleRow || stepDir != 0)) {
            s.track = 1 - s.track;
            game.SetMusicTrack(s.track);
            changed = true;
        } else if (settingsRow == 5 && (toggleRow || stepDir != 0)) {
            s.shake = !s.shake;
            changed = true;
        }
    } else {
        if (clicked) {
            for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
                if (CheckCollisionPointRec(mouse, SettingsKeyRowRect(i))) {
                    capturingKeyIndex = i;
                    settingsNotice = "PRESS NEW KEY (ESC TO CANCEL)";
                    game.Click();
                    return;
                }
            }
            if (CheckCollisionPointRec(mouse, SETTINGS_RESET_KEYS)) {
                Settings defaults{};
                s.keys = defaults.keys;
                settingsNotice = "DEFAULT KEYS RESTORED";
                changed = true;
            }
        }
    }

    if (changed) {
        game.SetSettings(s);
        s.Save();
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_ENTER) ||
            IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT)) {
            game.Click();
        }
    }
}

void UIManager::UpdateHowToPlay(Vector2 mouse, bool clicked) {
    Rectangle activeBackBtn = (guideTab == 1) ? GUIDE_DEMO_BACK_BTN : COMMON_BACK_BTN;
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) ||
        (clicked && CheckCollisionPointRec(mouse, activeBackBtn))) {
        game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    if (IsKeyPressed(KEY_TAB)) {
        guideTab = 1 - guideTab;
        if (guideTab == 1) {
            tutorialLesson = 0;
            tutorialStep = 0;
            tutorialStartedAt = GetTime();
            game.SetBoardPosition(56, 54);
            game.PrepareTutorial(0);
        } else {
            game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
        }
        game.Click();
    }

    if (clicked && CheckCollisionPointRec(mouse, GUIDE_TAB_INFO)) {
        guideTab = 0;
        game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
        game.Click();
    } else if (clicked && CheckCollisionPointRec(mouse, GUIDE_TAB_DEMO)) {
        guideTab = 1;
        tutorialLesson = 0;
        tutorialStep = 0;
        tutorialStartedAt = GetTime();
        game.SetBoardPosition(56, 54);
        game.PrepareTutorial(0);
        game.Click();
    }

    if (guideTab == 1) {
        for (int i = 0; i < 4; ++i) {
            if (clicked && CheckCollisionPointRec(mouse, GuideDemoChoiceRect(i))) {
                tutorialLesson = i;
                tutorialStep = 0;
                tutorialStartedAt = GetTime();
                game.PrepareTutorial(i);
                game.Click();
            }
        }

        double elapsed = GetTime() - tutorialStartedAt;
        double length = tutorialLesson == 0 ? 5.4 : tutorialLesson == 1 ? 4.3 : 5.3;
        if (elapsed >= length) {
            tutorialStep = 0;
            tutorialStartedAt = GetTime();
            game.PrepareTutorial(tutorialLesson);
            elapsed = 0.0;
        }
        const double controls[] = {0.7, 1.4, 2.1, 2.8, 3.6};
        const double spin[] = {1.0, 1.9};
        const double chain[] = {1.0, 2.4, 3.4};
        const double* times = tutorialLesson == 0 ? controls : tutorialLesson == 1 ? spin : chain;
        int count = tutorialLesson == 0 ? 5 : tutorialLesson == 1 ? 2 : 3;
        if (tutorialStep < count && elapsed >= times[tutorialStep]) {
            if (tutorialLesson == 0) {
                if (tutorialStep == 0) game.MoveBlockLeft();
                if (tutorialStep == 1) game.RotateBlock(false);
                if (tutorialStep == 2) game.RotateBlock(true);
                if (tutorialStep == 3) game.HoldBlock();
                if (tutorialStep == 4) game.HardDrop();
            } else if (tutorialLesson == 1) {
                if (tutorialStep == 0) game.RotateBlock(true);
                if (tutorialStep == 1) game.HardDrop();
            } else {
                if (tutorialStep == 1) game.PrepareTutorial(tutorialLesson, true);
                else game.HardDrop();
            }
            ++tutorialStep;
        }
    }
}

void UIManager::UpdateComingSoonMode(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_BACKSPACE) ||
        (clicked && CheckCollisionPointRec(mouse, COMMON_BACK_BTN))) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::UpdateHighScores(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) ||
        (clicked && CheckCollisionPointRec(mouse, COMMON_BACK_BTN))) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        scoreFilter = scoreFilter <= -1 ? 2 : scoreFilter - 1;
        game.Click();
    }
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        scoreFilter = scoreFilter >= 2 ? -1 : scoreFilter + 1;
        game.Click();
    }

    for (int i = 0; i < 4; ++i) {
        if (clicked && CheckCollisionPointRec(mouse, ScoreFilterTabRect(i))) {
            scoreFilter = i - 1;
            game.Click();
        }
    }
}

// ============================================================================
// DRAWING HELPERS
// ============================================================================

void UIManager::DrawTextCentered(const std::string& text, Rectangle bounds, float fontSize, Color color) const {
    const Font& font = assets.GetFont();
    float size = fontSize;
    Vector2 measured = MeasureTextEx(font, text.c_str(), size, UI::FONT_SPACING);
    while ((measured.x > bounds.width - 10.0f || measured.y > bounds.height - 4.0f) && size > 8.0f) {
        size -= 1.0f;
        measured = MeasureTextEx(font, text.c_str(), size, UI::FONT_SPACING);
    }
    Vector2 pos = {
        std::floor(bounds.x + (bounds.width - measured.x) * 0.5f),
        std::floor(bounds.y + (bounds.height - measured.y) * 0.5f)
    };
    DrawTextEx(font, text.c_str(), pos, size, UI::FONT_SPACING, color);
}

void UIManager::DrawTextLeft(const std::string& text, float x, float y, float fontSize, Color color) const {
    DrawTextEx(assets.GetFont(), text.c_str(), {std::floor(x), std::floor(y)},
               fontSize, UI::FONT_SPACING, color);
}

void UIManager::DrawArcadeButton(Rectangle bounds, const std::string& label, bool selected,
                                 float fontSize, Color textColor) const {
    assets.DrawButton(bounds, selected);
    std::string display = selected ? ("> " + label + " <") : label;
    DrawTextCentered(display, bounds, fontSize, selected ? UI::ACCENT_GOLD : textColor);
}

void UIManager::DrawBackButton(Rectangle bounds, bool selected) const {
    assets.DrawButton(bounds, selected);
    Rectangle iconDst = {bounds.x + 18.0f, bounds.y + (bounds.height - 28.0f) * 0.5f, 28.0f, 28.0f};
    assets.DrawIcon(IconKind::Back, iconDst);
    Rectangle textArea = {bounds.x + 48.0f, bounds.y, bounds.width - 58.0f, bounds.height};
    DrawTextCentered("BACK [ESC]", textArea, UI::FONT_BODY, selected ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY);
}

void UIManager::DrawKeyCap(Rectangle bounds, const std::string& label, Color accent) const {
    assets.DrawArcadePanel(bounds, accent, UI::PANEL_INNER);
    DrawTextCentered(label, bounds, UI::FONT_SMALL, UI::TEXT_PRIMARY);
}

void UIManager::DrawVolumeBar(Rectangle bounds, float value, bool enabled, bool highlighted) const {
    assets.DrawArcadePanel(bounds, highlighted ? UI::ACCENT_CYAN : UI::PANEL_BORDER_HI, UI::PANEL_INNER);
    constexpr int SEGMENTS = 10;
    int filled = static_cast<int>(std::lround(std::clamp(value, 0.0f, 1.0f) * SEGMENTS));
    float innerX = bounds.x + 8.0f;
    float innerY = bounds.y + 6.0f;
    float segW = (bounds.width - 16.0f - (SEGMENTS - 1) * 4.0f) / SEGMENTS;
    float segH = bounds.height - 12.0f;

    for (int i = 0; i < SEGMENTS; ++i) {
        Rectangle seg = {innerX + i * (segW + 4.0f), innerY, segW, segH};
        Color col = UI::PANEL_HEADER;
        if (i < filled) {
            col = !enabled ? UI::TEXT_DIM : (i >= 8 ? UI::ACCENT_GOLD : UI::ACCENT_CYAN);
        }
        DrawRectangleRec(seg, col);
    }
}

// ============================================================================
// SCREEN RENDERERS
// ============================================================================

void UIManager::Draw() {
    switch (state) {
        case ScreenState::MainMenu:
            DrawMainMenu();
            break;
        case ScreenState::SoloDifficulty:
            DrawSoloDifficulty();
            break;
        case ScreenState::Playing:
            DrawGameplayScreen();
            break;
        case ScreenState::Paused:
            DrawGameplayScreen();
            DrawPauseModal();
            break;
        case ScreenState::GameOver:
            DrawGameplayScreen();
            DrawGameOverModal();
            break;
        case ScreenState::Settings:
            if (settingsOrigin == ScreenState::Paused) {
                DrawGameplayScreen();
                DrawRectangle(0, 0, UI::WINDOW_WIDTH, UI::WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
            }
            DrawSettingsScreen();
            break;
        case ScreenState::HowToPlay:
            DrawHowToPlayScreen();
            break;
        case ScreenState::VsFriend:
            DrawComingSoonScreen(false);
            break;
        case ScreenState::VsAi:
            DrawComingSoonScreen(true);
            break;
        case ScreenState::HighScores:
            DrawHighScoresScreen();
            break;
    }
}

void UIManager::DrawMainMenu() const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    // Top-left Player Profile chip
    bool hoverProfile = CheckCollisionPointRec(mouse, MAIN_CHIP_PROFILE) || editingProfile;
    assets.DrawButton(MAIN_CHIP_PROFILE, hoverProfile);
    std::string shownTag = editingProfile
        ? ("TAG: " + profileDraft + (static_cast<int>(GetTime() * 2.5) % 2 == 0 ? "_" : " "))
        : ("PLAYER: " + profileName);
    DrawTextCentered(shownTag, MAIN_CHIP_PROFILE, UI::FONT_SMALL,
                     editingProfile ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY);

    // Top-right Pixel Icon Buttons (Sound, How to Play, Settings)
    bool audible = game.settings.music || game.settings.effects;
    bool hoverSound = CheckCollisionPointRec(mouse, MAIN_ICON_SOUND);
    assets.DrawButton(MAIN_ICON_SOUND, hoverSound);
    assets.DrawIcon(audible ? IconKind::SoundOn : IconKind::SoundOff,
                    {MAIN_ICON_SOUND.x + 8.0f, MAIN_ICON_SOUND.y + 8.0f, 32.0f, 32.0f});

    bool hoverGuide = CheckCollisionPointRec(mouse, MAIN_ICON_GUIDE);
    assets.DrawButton(MAIN_ICON_GUIDE, hoverGuide);
    assets.DrawIcon(IconKind::Guide,
                    {MAIN_ICON_GUIDE.x + 8.0f, MAIN_ICON_GUIDE.y + 8.0f, 32.0f, 32.0f});

    bool hoverSettings = CheckCollisionPointRec(mouse, MAIN_ICON_SETTINGS);
    assets.DrawButton(MAIN_ICON_SETTINGS, hoverSettings);
    assets.DrawIcon(IconKind::Settings,
                    {MAIN_ICON_SETTINGS.x + 8.0f, MAIN_ICON_SETTINGS.y + 8.0f, 32.0f, 32.0f});

    // Tooltip under top-right icons when hovered
    if (hoverSettings) {
        DrawTextCentered("SETTINGS", {662.0f, 76.0f, 168.0f, 18.0f}, UI::FONT_TINY, UI::ACCENT_CYAN);
    } else if (hoverGuide) {
        DrawTextCentered("HOW TO PLAY", {662.0f, 76.0f, 168.0f, 18.0f}, UI::FONT_TINY, UI::ACCENT_CYAN);
    } else if (hoverSound) {
        DrawTextCentered(audible ? "AUDIO: ON" : "AUDIO: MUTED",
                         {662.0f, 76.0f, 168.0f, 18.0f}, UI::FONT_TINY, UI::ACCENT_CYAN);
    }

    // Pixel Art TETRIS Logo with subtle retro float
    float bobOffset = std::floor(std::sin(static_cast<float>(GetTime() * 2.4)) * 3.0f);
    assets.DrawLogo(UI::WINDOW_WIDTH * 0.5f, 92.0f + bobOffset, 1.0f);
    DrawTextCentered("CLASSIC 2D ARCADE EDITION", {180.0f, 212.0f, 500.0f, 24.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);

    // 3 Centered Vertical Game Mode Buttons
    DrawArcadeButton(MAIN_BTN_SOLO, "SINGLE PLAYER", mainMenuIndex == 0);
    DrawArcadeButton(MAIN_BTN_FRIEND, "VS FRIEND", mainMenuIndex == 1);
    DrawArcadeButton(MAIN_BTN_AI, "VS AI", mainMenuIndex == 2);

    // Mode description strip below the 3 buttons
    const char* modeHints[3] = {
        "CLASSIC MARATHON  -  SELECT EASY / MEDIUM / HARD",
        "2-PLAYER LOCAL VERSUS  -  COMING SOON",
        "BATTLE AGAINST BOT  -  COMING SOON"
    };
    assets.DrawArcadePanel({190.0f, 496.0f, 480.0f, 42.0f}, UI::PANEL_BORDER_HI, UI::PANEL_INNER);
    DrawTextCentered(modeHints[mainMenuIndex], {196.0f, 496.0f, 468.0f, 42.0f},
                     UI::FONT_SMALL, UI::ACCENT_CYAN);

    // Bottom-left Highscores button & Bottom-right navigation hint
    bool hoverScores = CheckCollisionPointRec(mouse, MAIN_BTN_SCORES);
    assets.DrawButton(MAIN_BTN_SCORES, hoverScores);
    DrawTextCentered("TOP SCORES", MAIN_BTN_SCORES, UI::FONT_BODY,
                     hoverScores ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY);

    DrawTextCentered("ARROWS / ENTER: SELECT     ESC: QUIT",
                     {252.0f, 614.0f, 580.0f, 28.0f}, UI::FONT_SMALL, UI::TEXT_DIM);
}

void UIManager::DrawSoloDifficulty() const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    assets.DrawLogo(UI::WINDOW_WIDTH * 0.5f, 30.0f, 0.62f);
    DrawTextCentered("SELECT DIFFICULTY", {180.0f, 114.0f, 500.0f, 34.0f},
                     UI::FONT_HEADING, UI::TEXT_PRIMARY);
    DrawTextCentered("SINGLE PLAYER  -  CHOOSE INITIAL GRAVITY SPEED",
                     {160.0f, 152.0f, 540.0f, 24.0f}, UI::FONT_SMALL, UI::TEXT_MUTED);

    const Difficulty diffs[3] = {Difficulty::Easy, Difficulty::Normal, Difficulty::Hard};
    const int previewTileIds[3] = {5, 4, 7};  // Green, Yellow, Red pixel blocks

    for (int i = 0; i < 3; ++i) {
        Rectangle card = DifficultyCardRect(i);
        bool selected = difficultyIndex == i;
        assets.DrawButton(card, selected);

        // Decorative pixel block badge on left side of card
        assets.DrawBlockTile(previewTileIds[i], card.x + 24.0f, card.y + 31.0f, 30.0f);

        Color titleCol = selected ? DifficultyColor(diffs[i]) : UI::TEXT_PRIMARY;
        std::string title = selected
            ? (std::string("> ") + DifficultyLabel(diffs[i]) + " <")
            : DifficultyLabel(diffs[i]);

        DrawTextLeft(title, card.x + 74.0f, card.y + 22.0f, UI::FONT_HEADING, titleCol);
        DrawTextLeft(DifficultySubtitle(diffs[i]), card.x + 74.0f, card.y + 56.0f,
                     UI::FONT_SMALL, selected ? UI::TEXT_PRIMARY : UI::TEXT_MUTED);
    }

    DrawTextCentered("SPEED INCREASES EVERY 10 CLEARED LINES",
                     {180.0f, 534.0f, 500.0f, 26.0f}, UI::FONT_SMALL, UI::TEXT_DIM);

    bool hoverBack = CheckCollisionPointRec(mouse, COMMON_BACK_BTN);
    DrawBackButton(COMMON_BACK_BTN, hoverBack);
}

void UIManager::DrawGameplayScreen() const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    Vector2 shake = (game.settings.shake && state == ScreenState::Playing)
        ? game.GetShakeOffset()
        : Vector2{0.0f, 0.0f};
    Camera2D cam = {shake, {0.0f, 0.0f}, 0.0f, 1.0f};
    BeginMode2D(cam);

    // ================= LEFT HUD COLUMN =================
    // 1. HOLD Panel
    Rectangle holdPanel = {static_cast<float>(UI::LEFT_HUD_X), 28.0f, static_cast<float>(UI::HUD_COL_WIDTH), 178.0f};
    assets.DrawArcadePanel(holdPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("HOLD [" + Settings::KeyName(game.settings.keys[static_cast<int>(Action::Hold)]) + "]",
                     {holdPanel.x, holdPanel.y + 10.0f, holdPanel.width, 22.0f}, UI::FONT_BODY, UI::ACCENT_CYAN);

    Rectangle holdWell = {holdPanel.x + 18.0f, holdPanel.y + 38.0f, holdPanel.width - 36.0f, 102.0f};
    assets.DrawArcadePanel(holdWell, UI::PANEL_BORDER_LO, UI::PANEL_INNER);
    if (game.HasHeldBlock()) {
        Color tint = game.CanHoldBlock() ? WHITE : Fade(WHITE, 0.45f);
        game.GetHeldBlock().DrawCentered(holdWell, &assets, 24.0f, tint);
    } else {
        DrawTextCentered("EMPTY", holdWell, UI::FONT_SMALL, UI::TEXT_DIM);
    }
    DrawTextCentered(game.CanHoldBlock() ? "READY" : "LOCKED",
                     {holdPanel.x, holdPanel.y + 146.0f, holdPanel.width, 22.0f},
                     UI::FONT_TINY, game.CanHoldBlock() ? UI::ACCENT_GREEN : UI::TEXT_DIM);

    // 2. STATUS Panel (Difficulty, Level, Lines, Speed, Player)
    Rectangle statusPanel = {static_cast<float>(UI::LEFT_HUD_X), 220.0f, static_cast<float>(UI::HUD_COL_WIDTH), 228.0f};
    assets.DrawArcadePanel(statusPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("MODE", {statusPanel.x, statusPanel.y + 12.0f, statusPanel.width, 18.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextCentered(DifficultyLabel(game.GetDifficulty()),
                     {statusPanel.x, statusPanel.y + 34.0f, statusPanel.width, 26.0f},
                     UI::FONT_BUTTON, DifficultyColor(game.GetDifficulty()));

    DrawRectangleRec({statusPanel.x + 18.0f, statusPanel.y + 68.0f, statusPanel.width - 36.0f, 2.0f}, UI::PANEL_HEADER);

    DrawTextLeft("LEVEL", statusPanel.x + 20.0f, statusPanel.y + 84.0f, UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(game.GetLevel()), statusPanel.x + 136.0f, statusPanel.y + 82.0f, UI::FONT_BODY, UI::ACCENT_GOLD);

    DrawTextLeft("LINES", statusPanel.x + 20.0f, statusPanel.y + 118.0f, UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(game.GetLinesCleared()), statusPanel.x + 136.0f, statusPanel.y + 116.0f, UI::FONT_BODY, UI::TEXT_PRIMARY);

    char speedBuf[16];
    std::snprintf(speedBuf, sizeof(speedBuf), "%.2fS", game.GetDropInterval());
    DrawTextLeft("STEP", statusPanel.x + 20.0f, statusPanel.y + 152.0f, UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextLeft(speedBuf, statusPanel.x + 136.0f, statusPanel.y + 150.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);

    DrawRectangleRec({statusPanel.x + 18.0f, statusPanel.y + 182.0f, statusPanel.width - 36.0f, 2.0f}, UI::PANEL_HEADER);
    DrawTextCentered("P1: " + profileName,
                     {statusPanel.x + 8.0f, statusPanel.y + 192.0f, statusPanel.width - 16.0f, 24.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);

    // 3. Controls & Quick Action Panel
    Rectangle ctrlPanel = {static_cast<float>(UI::LEFT_HUD_X), 462.0f, static_cast<float>(UI::HUD_COL_WIDTH), 190.0f};
    assets.DrawArcadePanel(ctrlPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("CONTROLS", {ctrlPanel.x, ctrlPanel.y + 10.0f, ctrlPanel.width, 18.0f}, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("MOVE: ARROWS/AD", ctrlPanel.x + 16.0f, ctrlPanel.y + 38.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft("SPIN: UP/W & Z", ctrlPanel.x + 16.0f, ctrlPanel.y + 58.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft("DROP: SPACE", ctrlPanel.x + 16.0f, ctrlPanel.y + 78.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft("PAUSE: P / ESC", ctrlPanel.x + 16.0f, ctrlPanel.y + 98.0f, UI::FONT_TINY, UI::TEXT_MUTED);

    bool canClickHud = (state == ScreenState::Playing);
    assets.DrawButton(HUD_BTN_PAUSE, canClickHud && CheckCollisionPointRec(mouse, HUD_BTN_PAUSE));
    DrawTextCentered("PAUSE", HUD_BTN_PAUSE, UI::FONT_TINY, UI::TEXT_PRIMARY);

    bool audible = game.settings.music || game.settings.effects;
    assets.DrawButton(HUD_BTN_SOUND, canClickHud && CheckCollisionPointRec(mouse, HUD_BTN_SOUND));
    assets.DrawIcon(audible ? IconKind::SoundOn : IconKind::SoundOff,
                    {HUD_BTN_SOUND.x + 8.0f, HUD_BTN_SOUND.y + 8.0f, 28.0f, 28.0f});

    assets.DrawButton(HUD_BTN_FX, canClickHud && CheckCollisionPointRec(mouse, HUD_BTN_FX));
    DrawTextCentered("FX", HUD_BTN_FX, UI::FONT_TINY, UI::ACCENT_GOLD);

    // ================= CENTER PLAYFIELD =================
    game.Draw(&assets);

    // ================= RIGHT HUD COLUMN =================
    // 1. SCORE Panel
    Rectangle scorePanel = {static_cast<float>(UI::RIGHT_HUD_X), 28.0f, static_cast<float>(UI::HUD_COL_WIDTH), 122.0f};
    assets.DrawArcadePanel(scorePanel, UI::ACCENT_CYAN, UI::PANEL_BG);
    DrawTextCentered("SCORE", {scorePanel.x, scorePanel.y + 12.0f, scorePanel.width, 22.0f},
                     UI::FONT_BODY, UI::ACCENT_CYAN);
    Rectangle scoreWell = {scorePanel.x + 16.0f, scorePanel.y + 42.0f, scorePanel.width - 32.0f, 62.0f};
    assets.DrawArcadePanel(scoreWell, UI::PANEL_BORDER_LO, UI::PANEL_INNER);
    DrawTextCentered(std::to_string(game.score), scoreWell, UI::FONT_HEADING, UI::TEXT_PRIMARY);

    // 2. HIGH SCORE Panel
    int liveBest = std::max(scores.BestFor(profileName), game.score);
    Rectangle bestPanel = {static_cast<float>(UI::RIGHT_HUD_X), 164.0f, static_cast<float>(UI::HUD_COL_WIDTH), 112.0f};
    assets.DrawArcadePanel(bestPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("HIGH SCORE", {bestPanel.x, bestPanel.y + 12.0f, bestPanel.width, 20.0f},
                     UI::FONT_SMALL, UI::ACCENT_GOLD);
    Rectangle bestWell = {bestPanel.x + 16.0f, bestPanel.y + 40.0f, bestPanel.width - 32.0f, 54.0f};
    assets.DrawArcadePanel(bestWell, UI::PANEL_BORDER_LO, UI::PANEL_INNER);
    DrawTextCentered(std::to_string(liveBest), bestWell, UI::FONT_BUTTON, UI::ACCENT_GOLD);

    // 3. NEXT PIECE Panel
    Rectangle nextPanel = {static_cast<float>(UI::RIGHT_HUD_X), 290.0f, static_cast<float>(UI::HUD_COL_WIDTH), 198.0f};
    assets.DrawArcadePanel(nextPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("NEXT PIECE", {nextPanel.x, nextPanel.y + 12.0f, nextPanel.width, 22.0f},
                     UI::FONT_BODY, UI::ACCENT_CYAN);
    Rectangle nextWell = {nextPanel.x + 18.0f, nextPanel.y + 44.0f, nextPanel.width - 36.0f, 134.0f};
    assets.DrawArcadePanel(nextWell, UI::PANEL_BORDER_LO, UI::PANEL_INNER);
    game.GetNextBlock().DrawCentered(nextWell, &assets, 26.0f);

    // 4. Scoring Quick Legend
    Rectangle legendPanel = {static_cast<float>(UI::RIGHT_HUD_X), 502.0f, static_cast<float>(UI::HUD_COL_WIDTH), 150.0f};
    assets.DrawArcadePanel(legendPanel, UI::PANEL_BORDER_HI, UI::PANEL_BG);
    DrawTextCentered("LINE BONUS", {legendPanel.x, legendPanel.y + 12.0f, legendPanel.width, 18.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextLeft("1 LINE    100", legendPanel.x + 20.0f, legendPanel.y + 42.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("2 LINES   300", legendPanel.x + 20.0f, legendPanel.y + 66.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("3 LINES   500", legendPanel.x + 20.0f, legendPanel.y + 90.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("TETRIS    800", legendPanel.x + 20.0f, legendPanel.y + 114.0f, UI::FONT_TINY, UI::ACCENT_GOLD);

    EndMode2D();
}

void UIManager::DrawPauseModal() const {
    DrawRectangle(0, 0, UI::WINDOW_WIDTH, UI::WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
    Rectangle modal = {230.0f, 148.0f, 400.0f, 368.0f};
    assets.DrawArcadePanel(modal, UI::ACCENT_CYAN, UI::PANEL_BG);

    DrawTextCentered("GAME PAUSED", {modal.x, modal.y + 24.0f, modal.width, 36.0f},
                     UI::FONT_HEADING, UI::ACCENT_CYAN);
    DrawTextCentered("PRESS ESC OR P TO RESUME", {modal.x, modal.y + 62.0f, modal.width, 20.0f},
                     UI::FONT_TINY, UI::TEXT_MUTED);

    const Rectangle buttons[4] = {PAUSE_BTN_0, PAUSE_BTN_1, PAUSE_BTN_2, PAUSE_BTN_3};
    const char* labels[4] = {"RESUME", "RESTART", "SETTINGS", "MAIN MENU"};
    for (int i = 0; i < 4; ++i) {
        DrawArcadeButton(buttons[i], labels[i], pauseMenuIndex == i, UI::FONT_BODY);
    }
}

void UIManager::DrawGameOverModal() const {
    DrawRectangle(0, 0, UI::WINDOW_WIDTH, UI::WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
    Rectangle modal = {210.0f, 112.0f, 440.0f, 456.0f};
    assets.DrawArcadePanel(modal, UI::ACCENT_RED, UI::PANEL_BG);

    DrawTextCentered("GAME OVER", {modal.x, modal.y + 24.0f, modal.width, 40.0f},
                     UI::FONT_TITLE, UI::ACCENT_RED);

    if (newRecordAchieved) {
        DrawTextCentered("NEW PERSONAL RECORD!", {modal.x, modal.y + 72.0f, modal.width, 24.0f},
                         UI::FONT_SMALL, UI::ACCENT_GOLD);
    } else if (scoreSaveFailed) {
        DrawTextCentered("SCORE SAVE FAILED", {modal.x, modal.y + 72.0f, modal.width, 24.0f},
                         UI::FONT_SMALL, UI::ACCENT_RED);
    } else {
        DrawTextCentered(std::string("MODE: ") + DifficultyLabel(game.GetDifficulty()) +
                         "   |   LINES: " + std::to_string(game.GetLinesCleared()),
                         {modal.x, modal.y + 72.0f, modal.width, 24.0f}, UI::FONT_SMALL, UI::TEXT_MUTED);
    }

    Rectangle summaryBox = {modal.x + 36.0f, modal.y + 108.0f, modal.width - 72.0f, 166.0f};
    assets.DrawArcadePanel(summaryBox, UI::PANEL_BORDER_HI, UI::PANEL_INNER);

    DrawTextCentered("FINAL SCORE", {summaryBox.x, summaryBox.y + 16.0f, summaryBox.width, 20.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextCentered(std::to_string(game.score), {summaryBox.x, summaryBox.y + 42.0f, summaryBox.width, 36.0f},
                     UI::FONT_HEADING, UI::TEXT_PRIMARY);

    int best = std::max(scores.BestFor(profileName), game.score);
    DrawTextCentered("BEST (" + profileName + "): " + std::to_string(best),
                     {summaryBox.x, summaryBox.y + 114.0f, summaryBox.width, 26.0f},
                     UI::FONT_SMALL, UI::ACCENT_GOLD);

    DrawArcadeButton(OVER_BTN_RETRY, "PLAY AGAIN", gameOverIndex == 0, UI::FONT_BUTTON);
    DrawArcadeButton(OVER_BTN_MENU, "MAIN MENU", gameOverIndex == 1, UI::FONT_BUTTON);
}

void UIManager::DrawSettingsScreen() const {
    if (settingsOrigin != ScreenState::Paused) {
        assets.DrawBackground();
    }
    Vector2 mouse = GetMousePosition();

    Rectangle card = {70.0f, 26.0f, 720.0f, 554.0f};
    assets.DrawArcadePanel(card, UI::ACCENT_CYAN, UI::PANEL_BG);

    assets.DrawIcon(IconKind::Settings, {292.0f, 40.0f, 32.0f, 32.0f});
    DrawTextLeft("SETTINGS", 336.0f, 46.0f, UI::FONT_HEADING, UI::TEXT_PRIMARY);

    // Sub-tabs
    assets.DrawButton(SETTINGS_TAB_AUDIO, settingsTab == 0);
    DrawTextCentered("AUDIO & FX", SETTINGS_TAB_AUDIO, UI::FONT_BODY,
                     settingsTab == 0 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    assets.DrawButton(SETTINGS_TAB_KEYS, settingsTab == 1);
    DrawTextCentered("CONTROLS", SETTINGS_TAB_KEYS, UI::FONT_BODY,
                     settingsTab == 1 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    const Settings& s = game.settings;

    if (settingsTab == 0) {
        const char* labels[6] = {
            "BGM MUSIC", "BGM VOLUME", "SFX SOUND", "SFX VOLUME", "MUSIC TRACK", "SCREEN SHAKE"
        };
        for (int r = 0; r < 6; ++r) {
            Rectangle row = SettingsAudioRowRect(r);
            bool active = (settingsRow == r);
            assets.DrawArcadePanel(row, active ? UI::ACCENT_CYAN : UI::PANEL_BORDER_HI, UI::PANEL_INNER);
            DrawTextLeft(labels[r], row.x + 20.0f, row.y + 18.0f, UI::FONT_BODY,
                         active ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY);

            if (r == 0) {
                assets.DrawIcon(s.music ? IconKind::SoundOn : IconKind::SoundOff,
                                {row.x + 412.0f, row.y + 10.0f, 32.0f, 32.0f});
                DrawTextLeft(s.music ? "ON" : "OFF", row.x + 458.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.music ? UI::ACCENT_GREEN : UI::ACCENT_RED);
            } else if (r == 1) {
                DrawVolumeBar(SettingsVolumeBarRect(1), s.musicVolume, s.music, active);
                int pct = static_cast<int>(std::lround(s.musicVolume * 100.0f));
                DrawTextLeft(std::to_string(pct) + "%", row.x + 548.0f, row.y + 18.0f,
                             UI::FONT_SMALL, UI::TEXT_PRIMARY);
            } else if (r == 2) {
                assets.DrawIcon(s.effects ? IconKind::SoundOn : IconKind::SoundOff,
                                {row.x + 412.0f, row.y + 10.0f, 32.0f, 32.0f});
                DrawTextLeft(s.effects ? "ON" : "OFF", row.x + 458.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.effects ? UI::ACCENT_GREEN : UI::ACCENT_RED);
            } else if (r == 3) {
                DrawVolumeBar(SettingsVolumeBarRect(3), s.sfxVolume, s.effects, active);
                int pct = static_cast<int>(std::lround(s.sfxVolume * 100.0f));
                DrawTextLeft(std::to_string(pct) + "%", row.x + 548.0f, row.y + 18.0f,
                             UI::FONT_SMALL, UI::TEXT_PRIMARY);
            } else if (r == 4) {
                DrawTextCentered(s.track == 0 ? "< CRAZY CHIPTUNE >" : "< OVERWORLD THEME >",
                                 {row.x + 300.0f, row.y, 300.0f, row.height}, UI::FONT_SMALL, UI::ACCENT_CYAN);
            } else if (r == 5) {
                DrawTextLeft(s.shake ? "ON" : "OFF", row.x + 458.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.shake ? UI::ACCENT_GREEN : UI::TEXT_MUTED);
            }
        }
        DrawTextCentered("CLICK OR USE ARROWS + ENTER TO ADJUST",
                         {140.0f, 550.0f, 580.0f, 22.0f}, UI::FONT_TINY, UI::TEXT_DIM);
    } else {
        for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
            Rectangle box = SettingsKeyRowRect(i);
            bool capturing = (capturingKeyIndex == i);
            bool hovered = CheckCollisionPointRec(mouse, box);
            assets.DrawButton(box, capturing || hovered);
            DrawTextCentered(Settings::ActionName(static_cast<Action>(i)),
                             {box.x + 8.0f, box.y + 8.0f, box.width - 16.0f, 22.0f},
                             UI::FONT_SMALL, UI::TEXT_MUTED);
            DrawTextCentered(capturing ? "PRESS KEY..." : Settings::KeyName(s.keys[i]),
                             {box.x + 8.0f, box.y + 34.0f, box.width - 16.0f, 24.0f},
                             UI::FONT_BODY, capturing ? UI::ACCENT_GREEN : UI::ACCENT_GOLD);
        }

        bool hoverReset = CheckCollisionPointRec(mouse, SETTINGS_RESET_KEYS);
        assets.DrawButton(SETTINGS_RESET_KEYS, hoverReset);
        DrawTextCentered("RESET DEFAULT KEYS", SETTINGS_RESET_KEYS, UI::FONT_SMALL, UI::TEXT_PRIMARY);

        if (!settingsNotice.empty()) {
            DrawTextCentered(settingsNotice, {140.0f, 502.0f, 580.0f, 24.0f}, UI::FONT_SMALL, UI::ACCENT_CYAN);
        }
    }

    bool hoverBack = CheckCollisionPointRec(mouse, COMMON_BACK_BTN);
    DrawBackButton(COMMON_BACK_BTN, hoverBack);
}

void UIManager::DrawHowToPlayScreen() const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    assets.DrawIcon(IconKind::Guide, {276.0f, 32.0f, 32.0f, 32.0f});
    DrawTextLeft("HOW TO PLAY", 322.0f, 38.0f, UI::FONT_HEADING, UI::TEXT_PRIMARY);

    assets.DrawButton(GUIDE_TAB_INFO, guideTab == 0);
    DrawTextCentered("CONTROLS & RULES", GUIDE_TAB_INFO, UI::FONT_SMALL,
                     guideTab == 0 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    assets.DrawButton(GUIDE_TAB_DEMO, guideTab == 1);
    DrawTextCentered("LIVE DEMO", GUIDE_TAB_DEMO, UI::FONT_SMALL,
                     guideTab == 1 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    if (guideTab == 0) {
        // Left Panel: Controls
        Rectangle ctrlCard = {44.0f, 142.0f, 376.0f, 434.0f};
        assets.DrawArcadePanel(ctrlCard, UI::ACCENT_CYAN, UI::PANEL_BG);
        DrawTextCentered("ARCADE CONTROLS", {ctrlCard.x, ctrlCard.y + 14.0f, ctrlCard.width, 24.0f},
                         UI::FONT_BODY, UI::ACCENT_CYAN);

        struct KeyItem { const char* keys; const char* desc; };
        const KeyItem items[] = {
            {"A / D / L-R", "MOVE PIECE"},
            {"W / UP",      "ROTATE RIGHT (CW)"},
            {"Z",           "ROTATE LEFT (CCW)"},
            {"S / DOWN",    "SOFT DROP (+1/ROW)"},
            {"SPACE",       "HARD DROP (+2/ROW)"},
            {"C",           "HOLD / SWAP PIECE"},
            {"P / ESC",     "PAUSE / BACK"},
            {"ENTER",       "CONFIRM / RETRY"}
        };
        for (int i = 0; i < 8; ++i) {
            float ry = ctrlCard.y + 52.0f + i * 46.0f;
            DrawKeyCap({ctrlCard.x + 16.0f, ry, 146.0f, 34.0f}, items[i].keys, UI::PANEL_BORDER_HI);
            DrawTextLeft(items[i].desc, ctrlCard.x + 174.0f, ry + 11.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
        }

        // Right Top Panel: Rules
        Rectangle rulesCard = {440.0f, 142.0f, 376.0f, 168.0f};
        assets.DrawArcadePanel(rulesCard, UI::PANEL_BORDER_HI, UI::PANEL_BG);
        DrawTextCentered("CORE RULES", {rulesCard.x, rulesCard.y + 14.0f, rulesCard.width, 22.0f},
                         UI::FONT_BODY, UI::ACCENT_GOLD);
        DrawTextLeft("- FILL 10-WIDE ROWS TO CLEAR", rulesCard.x + 18.0f, rulesCard.y + 50.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
        DrawTextLeft("- EVERY 10 LINES = LEVEL UP", rulesCard.x + 18.0f, rulesCard.y + 76.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
        DrawTextLeft("- GHOST PIECE SHOWS LANDING", rulesCard.x + 18.0f, rulesCard.y + 102.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
        DrawTextLeft("- 0.5S LOCK DELAY & SRS KICKS", rulesCard.x + 18.0f, rulesCard.y + 128.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);

        // Right Bottom Panel: Scoring Table
        Rectangle scoreCard = {440.0f, 326.0f, 376.0f, 250.0f};
        assets.DrawArcadePanel(scoreCard, UI::PANEL_BORDER_HI, UI::PANEL_BG);
        DrawTextCentered("SCORING TABLE", {scoreCard.x, scoreCard.y + 14.0f, scoreCard.width, 22.0f},
                         UI::FONT_BODY, UI::ACCENT_GREEN);

        struct ScoreRow { const char* action; const char* pts; Color col; };
        const ScoreRow rows[] = {
            {"SINGLE (1 LINE)",  "+100",       UI::TEXT_PRIMARY},
            {"DOUBLE (2 LINES)", "+300",       UI::TEXT_PRIMARY},
            {"TRIPLE (3 LINES)", "+500",       UI::TEXT_PRIMARY},
            {"TETRIS (4 LINES)", "+800",       UI::ACCENT_GOLD},
            {"T-SPIN (0-3 LN)",  "+400..1600", UI::ACCENT_MAGENTA},
            {"BACK-TO-BACK",     "+50% BASE",  UI::ACCENT_CYAN},
            {"COMBO CHAIN",      "+50 X",      UI::ACCENT_GREEN}
        };
        for (int i = 0; i < 7; ++i) {
            float ry = scoreCard.y + 48.0f + i * 27.0f;
            DrawTextLeft(rows[i].action, scoreCard.x + 20.0f, ry, UI::FONT_TINY, UI::TEXT_MUTED);
            DrawTextLeft(rows[i].pts, scoreCard.x + 240.0f, ry, UI::FONT_TINY, rows[i].col);
        }
    } else {
        // Live interactive engine demo
        game.Draw(&assets);

        Rectangle infoCard = {396.0f, 142.0f, 424.0f, 434.0f};
        assets.DrawArcadePanel(infoCard, UI::ACCENT_CYAN, UI::PANEL_BG);

        const char* names[4] = {"CONTROLS", "T-SPIN", "COMBO", "B2B TETRIS"};
        for (int i = 0; i < 4; ++i) {
            Rectangle btn = GuideDemoChoiceRect(i);
            assets.DrawButton(btn, i == tutorialLesson);
            DrawTextCentered(names[i], btn, UI::FONT_SMALL,
                             i == tutorialLesson ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY);
        }

        const char* desc[4][3] = {
            {"WATCH REAL-TIME PIECE", "MOVEMENT, SRS ROTATION,", "HOLD SWAP & HARD DROP."},
            {"ROTATE T INTO A 3-CORNER", "POCKET BEFORE LOCKING", "FOR MASSIVE T-SPIN BONUS!"},
            {"CLEAR LINES ON BACK-TO-", "BACK PIECES TO STACK", "+50 X COMBO MULTIPLIERS."},
            {"CHAIN TETRIS OR T-SPIN", "LINE CLEARS FOR AN EXTRA", "+50% BACK-TO-BACK BONUS!"}
        };
        for (int line = 0; line < 3; ++line) {
            DrawTextCentered(desc[tutorialLesson][line],
                             {infoCard.x + 16.0f, 286.0f + line * 28.0f, infoCard.width - 32.0f, 24.0f},
                             UI::FONT_SMALL, UI::TEXT_PRIMARY);
        }

        Rectangle demoScoreBox = {infoCard.x + 36.0f, 396.0f, infoCard.width - 72.0f, 76.0f};
        assets.DrawArcadePanel(demoScoreBox, UI::PANEL_BORDER_HI, UI::PANEL_INNER);
        DrawTextCentered("DEMO SCORE", {demoScoreBox.x, demoScoreBox.y + 12.0f, demoScoreBox.width, 18.0f},
                         UI::FONT_TINY, UI::TEXT_MUTED);
        DrawTextCentered(std::to_string(game.score),
                         {demoScoreBox.x, demoScoreBox.y + 34.0f, demoScoreBox.width, 32.0f},
                         UI::FONT_HEADING, UI::ACCENT_GOLD);

        DrawTextCentered("AUTO-LOOPING DEMO (NOT SAVED)",
                         {infoCard.x, 514.0f, infoCard.width, 22.0f}, UI::FONT_TINY, UI::TEXT_DIM);
    }

    Rectangle activeBackBtn = (guideTab == 1) ? GUIDE_DEMO_BACK_BTN : COMMON_BACK_BTN;
    bool hoverBack = CheckCollisionPointRec(mouse, activeBackBtn);
    DrawBackButton(activeBackBtn, hoverBack);
}

void UIManager::DrawComingSoonScreen(bool isAiMode) const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    DrawTextCentered(isAiMode ? "VS AI  -  BOT ARENA" : "VS FRIEND  -  2P VERSUS",
                     {130.0f, 46.0f, 600.0f, 36.0f}, UI::FONT_HEADING, UI::ACCENT_CYAN);

    Rectangle mainCard = {90.0f, 102.0f, 680.0f, 462.0f};
    assets.DrawArcadePanel(mainCard, UI::PANEL_BORDER_HI, UI::PANEL_BG);

    // Dual preview mini-arenas
    for (int side = 0; side < 2; ++side) {
        float bx = side == 0 ? 154.0f : 506.0f;
        float by = 148.0f;
        Rectangle miniWell = {bx - 6.0f, by - 6.0f, 212.0f, 252.0f};
        assets.DrawArcadePanel(miniWell, side == 0 ? UI::ACCENT_CYAN : UI::ACCENT_MAGENTA, UI::PANEL_INNER);
        DrawTextCentered(side == 0 ? "PLAYER 1" : (isAiMode ? "TETRIS BOT" : "PLAYER 2"),
                         {miniWell.x, miniWell.y - 26.0f, miniWell.width, 20.0f},
                         UI::FONT_SMALL, side == 0 ? UI::ACCENT_CYAN : UI::ACCENT_MAGENTA);

        for (int r = 0; r < 12; ++r) {
            for (int c = 0; c < 10; ++c) {
                int tile = 0;
                if (r >= 9 && ((r + c + side) % 3 != 0)) {
                    tile = 1 + ((r * 3 + c + side * 2) % 7);
                }
                assets.DrawBlockTile(tile, bx + c * 20.0f, by + r * 20.0f, 20.0f);
            }
        }
    }

    DrawTextCentered("VS", {386.0f, 246.0f, 88.0f, 44.0f}, UI::FONT_TITLE, UI::ACCENT_GOLD);

    // Coming Soon Neon Badge
    Rectangle badge = {250.0f, 420.0f, 360.0f, 50.0f};
    assets.DrawArcadePanel(badge, UI::ACCENT_GOLD, UI::PANEL_INNER);
    DrawTextCentered("COMING SOON", badge, UI::FONT_HEADING, UI::ACCENT_GOLD);

    DrawTextCentered(isAiMode
                         ? "DUAL-BOARD HEURISTIC AI OPPONENT IN DEVELOPMENT"
                         : "LOCAL 2-PLAYER SPLIT KEYBOARD & GARBAGE ATTACKS",
                     {120.0f, 492.0f, 620.0f, 28.0f}, UI::FONT_SMALL, UI::TEXT_MUTED);

    bool hoverBack = CheckCollisionPointRec(mouse, COMMON_BACK_BTN);
    DrawBackButton(COMMON_BACK_BTN, hoverBack);
}

void UIManager::DrawHighScoresScreen() const {
    assets.DrawBackground();
    Vector2 mouse = GetMousePosition();

    DrawTextCentered("ARCADE LEADERBOARD", {160.0f, 42.0f, 540.0f, 38.0f},
                     UI::FONT_HEADING, UI::ACCENT_GOLD);

    const char* tabs[4] = {"ALL", "EASY", "MEDIUM", "HARD"};
    for (int i = 0; i < 4; ++i) {
        Rectangle r = ScoreFilterTabRect(i);
        bool active = (scoreFilter == i - 1);
        assets.DrawButton(r, active);
        DrawTextCentered(tabs[i], r, UI::FONT_SMALL, active ? UI::ACCENT_GOLD : UI::TEXT_MUTED);
    }

    Rectangle table = {80.0f, 162.0f, 700.0f, 408.0f};
    assets.DrawArcadePanel(table, UI::PANEL_BORDER_HI, UI::PANEL_BG);

    DrawTextLeft("#",     108.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("NAME",  164.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("SCORE", 342.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("MODE",  486.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("LINES", 604.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("DATE",  692.0f, 182.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);

    DrawRectangleRec({100.0f, 206.0f, 660.0f, 2.0f}, UI::PANEL_HEADER);

    const auto entries = scores.Top(scoreFilter);
    if (entries.empty()) {
        DrawTextCentered("NO HIGH SCORES RECORDED YET", {100.0f, 320.0f, 660.0f, 40.0f},
                         UI::FONT_BODY, UI::TEXT_DIM);
    } else {
        for (std::size_t i = 0; i < entries.size() && i < 10; ++i) {
            float ry = 222.0f + static_cast<float>(i) * 32.0f;
            Color rowCol = (i == 0) ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY;

            DrawTextLeft(std::to_string(i + 1), 108.0f, ry, UI::FONT_SMALL, rowCol);
            DrawTextLeft(entries[i].name, 164.0f, ry, UI::FONT_SMALL, rowCol);
            DrawTextLeft(std::to_string(entries[i].score), 342.0f, ry, UI::FONT_SMALL, rowCol);
            DrawTextLeft(DifficultyLabel(static_cast<Difficulty>(entries[i].difficulty)),
                         486.0f, ry, UI::FONT_SMALL, rowCol);
            DrawTextLeft(std::to_string(entries[i].lines), 604.0f, ry, UI::FONT_SMALL, rowCol);

            std::time_t ts = static_cast<std::time_t>(entries[i].timestamp);
            std::tm* tmPtr = std::localtime(&ts);
            char dateBuf[16] = "--/--";
            if (tmPtr != nullptr) {
                std::strftime(dateBuf, sizeof(dateBuf), "%d/%m", tmPtr);
            }
            DrawTextLeft(dateBuf, 692.0f, ry, UI::FONT_SMALL, UI::TEXT_MUTED);
        }
    }

    bool hoverBack = CheckCollisionPointRec(mouse, COMMON_BACK_BTN);
    DrawBackButton(COMMON_BACK_BTN, hoverBack);
}
