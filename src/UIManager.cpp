#include "UIManager.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include "PlayerProfile.h"
#include "colors.h"

namespace {

// ============================================================================
// 600 x 680 MENU GEOMETRY (Balanced & Symmetrical with Solo Game window)
// ============================================================================
constexpr Rectangle MENU_PROFILE_CHIP = {40.0f,  126.0f, 268.0f, 54.0f};
constexpr Rectangle MENU_SCORES_CHIP  = {324.0f, 126.0f, 236.0f, 54.0f};

// Mode Rows (centered: 58 + 12 + 290 = 360px -> x = 120..480)
constexpr float MODE_ICON_X = 120.0f;
constexpr float MODE_ICON_W = 58.0f;
constexpr float MODE_ICON_H = 58.0f;
constexpr float MODE_BTN_X  = 190.0f;
constexpr float MODE_BTN_W  = 290.0f;
constexpr float MODE_BTN_H  = 58.0f;

constexpr Rectangle MENU_ICON_1P = {MODE_ICON_X, 344.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_1P  = {MODE_BTN_X,  344.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_1P  = {MODE_ICON_X, 344.0f, MODE_ICON_W + 12.0f + MODE_BTN_W, MODE_BTN_H};

constexpr Rectangle MENU_ICON_2P = {MODE_ICON_X, 412.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_2P  = {MODE_BTN_X,  412.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_2P  = {MODE_ICON_X, 412.0f, MODE_ICON_W + 12.0f + MODE_BTN_W, MODE_BTN_H};

constexpr Rectangle MENU_ICON_AI = {MODE_ICON_X, 480.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_AI  = {MODE_BTN_X,  480.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_AI  = {MODE_ICON_X, 480.0f, MODE_ICON_W + 12.0f + MODE_BTN_W, MODE_BTN_H};

constexpr Rectangle MENU_BTN_SETTINGS = {120.0f, 556.0f, 172.0f, 64.0f};
constexpr Rectangle MENU_BTN_GUIDE    = {308.0f, 556.0f, 172.0f, 64.0f};

// ============================================================================
// 600 x 680 SOLO DIFFICULTY GEOMETRY
// ============================================================================
constexpr Rectangle DIFF_BTN_EASY   = {220.0f, 200.0f, 160.0f, 88.0f};
constexpr Rectangle DIFF_BTN_MEDIUM = {211.0f, 326.0f, 178.0f, 88.0f};
constexpr Rectangle DIFF_BTN_HARD   = {220.0f, 452.0f, 160.0f, 88.0f};
constexpr Rectangle PORTRAIT_BACK_BTN = {210.0f, 602.0f, 180.0f, 48.0f};

Rectangle DifficultyBtnRect(int idx) {
    if (idx == 0) return DIFF_BTN_EASY;
    if (idx == 1) return DIFF_BTN_MEDIUM;
    return DIFF_BTN_HARD;
}

// ============================================================================
// SOLO IN-GAME 600 x 680 HUD & MODAL GEOMETRY (3-Column Centered Layout)
// ============================================================================
constexpr Rectangle HUD_HOLD_FRAME  = {14.0f,  30.0f,  112.0f, 126.0f};
constexpr Rectangle HUD_INFO_BOX    = {14.0f,  430.0f, 112.0f, 220.0f};
constexpr Rectangle HUD_NEXT_FRAME  = {474.0f, 30.0f,  112.0f, 134.0f};
constexpr Rectangle HUD_PAUSE_BTN   = {474.0f, 582.0f, 112.0f, 68.0f};

// Pause Modal centered inside 600 x 680
constexpr Rectangle PAUSE_MODAL_RECT   = {116.0f, 144.0f, 368.0f, 392.0f};
constexpr Rectangle PAUSE_BTN_RESUME   = {162.0f, 234.0f, 130.0f, 78.0f};
constexpr Rectangle PAUSE_BTN_RETRY    = {308.0f, 234.0f, 130.0f, 78.0f};
constexpr Rectangle PAUSE_BTN_SETTINGS = {162.0f, 334.0f, 276.0f, 46.0f};
constexpr Rectangle PAUSE_BTN_MENU     = {162.0f, 394.0f, 276.0f, 46.0f};

// Game Over Modal centered inside 600 x 680
constexpr Rectangle OVER_MODAL_RECT = {108.0f, 128.0f, 384.0f, 424.0f};
constexpr Rectangle OVER_BTN_RETRY  = {152.0f, 418.0f, 136.0f, 82.0f};
constexpr Rectangle OVER_BTN_MENU   = {312.0f, 432.0f, 136.0f, 56.0f};

// ============================================================================
// VERSUS 920 x 680 MODAL GEOMETRY (HUD columns at x = 14 and x = 794)
// ============================================================================
// TWO PLAYERS controls intro (600 x 680 portrait menu)
constexpr Rectangle INTRO_PANEL_P1 = {40.0f,  150.0f, 250.0f, 236.0f};
constexpr Rectangle INTRO_PANEL_P2 = {310.0f, 150.0f, 250.0f, 236.0f};
constexpr Rectangle INTRO_RULES    = {40.0f,  400.0f, 520.0f, 120.0f};
constexpr Rectangle INTRO_BTN_START = {136.0f, 538.0f, 150.0f, 82.0f};
constexpr Rectangle INTRO_BTN_BACK  = {314.0f, 552.0f, 150.0f, 54.0f};

constexpr Rectangle VS_MODAL      = {280.0f, 160.0f, 360.0f, 352.0f};
constexpr Rectangle VS_BTN_TOP    = {322.0f, 330.0f, 276.0f, 46.0f};
constexpr Rectangle VS_BTN_MIDDLE = {322.0f, 388.0f, 276.0f, 46.0f};
constexpr Rectangle VS_BTN_BOTTOM = {322.0f, 446.0f, 276.0f, 46.0f};

}  // namespace

UIManager::UIManager(Game& gameRef, AssetManager& assetsRef, ScoreStore& scoresRef)
    : game(gameRef), assets(assetsRef), scores(scoresRef) {
    Settings loaded = Settings::Load();
    game.SetSettings(loaded);
    game.SetMusicTrack(loaded.track);
    game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
    PauseMusicStream(game.music);
    aiMatch = std::make_unique<AIMatch>(game);
    duoMatch = std::make_unique<TwoPlayerMatch>(game);

    profileName = PlayerProfile::Load();
    if (profileName.empty()) {
        profileName = "PLAYER1";
        PlayerProfile::Save(profileName);
    }

    // Initialize symmetrical drifting background blocks for 600 x 680 Menu
    const float xs[8] = {24.0f, 72.0f, 120.0f, 168.0f, 412.0f, 460.0f, 508.0f, 556.0f};
    const float ys[8] = {80.0f, 260.0f, 440.0f, 160.0f, 180.0f, 410.0f, 250.0f, 110.0f};
    for (int i = 0; i < 8; ++i) {
        bgParticles[i] = {
            xs[i],
            ys[i],
            14.0f + (i % 3) * 7.0f,
            1 + (i % 7),
            (i % 2 == 0) ? 16.0f : 20.0f
        };
    }

    activeLayout = WindowLayout::PortraitMenu;
    currentWinW = UI::MENU_WINDOW_WIDTH;
    currentWinH = UI::MENU_WINDOW_HEIGHT;
}

WindowLayout UIManager::DesiredLayoutFor(ScreenState target) const {
    switch (target) {
        case ScreenState::MainMenu:
        case ScreenState::SoloDifficulty:
        case ScreenState::Guide:
        case ScreenState::TwoPlayersIntro:
        case ScreenState::HighScores:
            return WindowLayout::PortraitMenu;
        case ScreenState::Settings:
            return (settingsOrigin == ScreenState::Paused)
                ? WindowLayout::SoloGame
                : WindowLayout::PortraitMenu;
        case ScreenState::Playing:
        case ScreenState::Paused:
        case ScreenState::GameOver:
            return WindowLayout::SoloGame;
        case ScreenState::TwoPlayers:
        case ScreenState::PlayVsAI:
            return WindowLayout::VersusArena;
    }
    return WindowLayout::PortraitMenu;
}

void UIManager::SyncWindowLayout() {
    WindowLayout desired = DesiredLayoutFor(state);
    if (desired == activeLayout) return;

    int targetW = UI::MENU_WINDOW_WIDTH;
    int targetH = UI::MENU_WINDOW_HEIGHT;
    if (desired == WindowLayout::SoloGame) {
        targetW = UI::GAME_WINDOW_WIDTH;
        targetH = UI::GAME_WINDOW_HEIGHT;
    } else if (desired == WindowLayout::VersusArena) {
        targetW = UI::VERSUS_WINDOW_WIDTH;
        targetH = UI::VERSUS_WINDOW_HEIGHT;
    }

    if (targetW != currentWinW || targetH != currentWinH) {
        SetWindowSize(targetW, targetH);

        int monitor = GetCurrentMonitor();
        Vector2 monPos = GetMonitorPosition(monitor);
        int monW = GetMonitorWidth(monitor);
        int monH = GetMonitorHeight(monitor);
        if (monW > 0 && monH > 0) {
            int posX = static_cast<int>(monPos.x) + std::max(0, (monW - targetW) / 2);
            int posY = static_cast<int>(monPos.y) + std::max(28, (monH - targetH) / 2);
            SetWindowPosition(posX, posY);
        }
        currentWinW = targetW;
        currentWinH = targetH;
    }

    activeLayout = desired;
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

const char* UIManager::DifficultySpeedDesc(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return "SLOW  -  0.45S / STEP";
        case Difficulty::Normal: return "NORMAL - 0.25S / STEP";
        case Difficulty::Hard: return "FAST  -  0.10S / STEP";
    }
    return "";
}

Color UIManager::DifficultyColor(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return UI::ACCENT_ORANGE;
        case Difficulty::Normal: return UI::ACCENT_GOLD;
        case Difficulty::Hard: return UI::ACCENT_RED;
    }
    return UI::ACCENT_CYAN;
}

void UIManager::StartSoloGame(Difficulty diff) {
    preGameBestScore = scores.BestFor(profileName);
    newRecordAchieved = false;

    game.ClearControlScheme();
    game.SetBoardPosition(UI::BOARD_X, UI::BOARD_Y);
    game.StartNewGame(diff);
    if (game.settings.music) {
        ResumeMusicStream(game.music);
    } else {
        PauseMusicStream(game.music);
    }
    lastDropUpdateTime = GetTime();
    state = ScreenState::Playing;
    SyncWindowLayout();
}

VersusMatch* UIManager::ActiveMatch() const {
    if (state == ScreenState::PlayVsAI) return aiMatch.get();
    if (state == ScreenState::TwoPlayers) return duoMatch.get();
    return nullptr;
}

void UIManager::StartMatch(ScreenState mode, Difficulty diff) {
    state = mode;
    ActiveMatch()->Start(diff);
    if (game.settings.music) {
        ResumeMusicStream(game.music);
    } else {
        PauseMusicStream(game.music);
    }
    versusFocus = 0;
    SyncWindowLayout();
}

void UIManager::LeaveVersusToMenu() {
    PauseMusicStream(game.music);
    game.OpenMenu();
    state = ScreenState::MainMenu;
}

void UIManager::OpenSettingsFrom(ScreenState origin) {
    settingsOrigin = origin;
    capturingKeyIndex = -1;
    settingsRow = 0;
    settingsNotice.clear();
    game.OpenMenu();
    state = ScreenState::Settings;
    SyncWindowLayout();
}

// ============================================================================
// UPDATE DISPATCHER & HANDLERS
// ============================================================================

void UIManager::Update() {
    SyncWindowLayout();
    UpdateMusicStream(game.music);

    // Animate drifting background pixel tiles across full Menu height
    if (activeLayout == WindowLayout::PortraitMenu) {
        float dt = GetFrameTime();
        for (BgParticle& p : bgParticles) {
            p.y += p.speed * dt;
            if (p.y > 660.0f) {
                p.y = 12.0f;
            }
        }
    }

    Vector2 mouse = GetMousePosition();
    bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    switch (state) {
        case ScreenState::MainMenu:
            UpdateMainMenu(mouse, clicked, mouseDown);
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
        case ScreenState::Guide:
            UpdateGuide(mouse, clicked);
            break;
        case ScreenState::TwoPlayersIntro:
            UpdateTwoPlayersIntro(mouse, clicked);
            break;
        case ScreenState::TwoPlayers:
        case ScreenState::PlayVsAI:
            UpdateVersusMatch(mouse, clicked);
            break;
        case ScreenState::HighScores:
            UpdateHighScores(mouse, clicked);
            break;
    }

    SyncWindowLayout();
}

void UIManager::UpdateMainMenu(Vector2 mouse, bool clicked, bool /*mouseDown*/) {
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
        if (IsKeyPressed(KEY_ENTER) || (clicked && !CheckCollisionPointRec(mouse, MENU_PROFILE_CHIP))) {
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

    // Keyboard navigation across 0=1P, 1=2P, 2=AI, 3=Settings, 4=Guide
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        if (menuFocus < 2) menuFocus++;
        else if (menuFocus == 2) menuFocus = 3;
        else menuFocus = 0;
        game.Click();
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        if (menuFocus >= 3) menuFocus = 2;
        else if (menuFocus > 0) menuFocus--;
        else menuFocus = 3;
        game.Click();
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) ||
        IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        if (menuFocus == 3) { menuFocus = 4; game.Click(); }
        else if (menuFocus == 4) { menuFocus = 3; game.Click(); }
    }

    const Rectangle hitBoxes[5] = {
        MENU_HIT_1P, MENU_HIT_2P, MENU_HIT_AI, MENU_BTN_SETTINGS, MENU_BTN_GUIDE
    };
    int triggered = -1;
    for (int i = 0; i < 5; ++i) {
        if (CheckCollisionPointRec(mouse, hitBoxes[i])) {
            menuFocus = i;
            if (clicked) triggered = i;
        }
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = menuFocus;
    }

    if (triggered == 1) {
        // 2 người: hiện bảng hướng dẫn phím trước, không cần chọn độ khó
        introFocus = 0;
        game.OpenMenu();
        state = ScreenState::TwoPlayersIntro;
        return;
    } else if (triggered == 0 || triggered == 2) {
        // 1P và VS AI dùng chung màn chọn độ khó
        pendingMode = (triggered == 2) ? ScreenState::PlayVsAI : ScreenState::Playing;
        diffFocus = static_cast<int>(game.GetDifficulty());
        game.OpenMenu();
        state = ScreenState::SoloDifficulty;
        return;
    } else if (triggered == 3) {
        OpenSettingsFrom(ScreenState::MainMenu);
        return;
    } else if (triggered == 4) {
        game.OpenMenu();
        state = ScreenState::Guide;
        return;
    }

    if (clicked && CheckCollisionPointRec(mouse, MENU_PROFILE_CHIP)) {
        editingProfile = true;
        profileDraft = profileName;
        game.Click();
    } else if (clicked && CheckCollisionPointRec(mouse, MENU_SCORES_CHIP)) {
        scoreFilter = -1;
        game.OpenMenu();
        state = ScreenState::HighScores;
    }
}

void UIManager::UpdateSoloDifficulty(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        diffFocus = (diffFocus + 1) % 4;
        game.Click();
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        diffFocus = (diffFocus + 3) % 4;
        game.Click();
    }
    if (IsKeyPressed(KEY_ONE)) diffFocus = 0;
    if (IsKeyPressed(KEY_TWO)) diffFocus = 1;
    if (IsKeyPressed(KEY_THREE)) diffFocus = 2;

    int triggered = -1;
    for (int i = 0; i < 3; ++i) {
        if (CheckCollisionPointRec(mouse, DifficultyBtnRect(i))) {
            diffFocus = i;
            if (clicked) triggered = i;
        }
    }
    if (CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN)) {
        diffFocus = 3;
        if (clicked) triggered = 3;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = diffFocus;
    }

    if (triggered >= 0 && triggered <= 2) {
        game.Click();
        if (pendingMode != ScreenState::Playing) {
            StartMatch(pendingMode, static_cast<Difficulty>(triggered));
        } else {
            StartSoloGame(static_cast<Difficulty>(triggered));
        }
    } else if (triggered == 3) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::UpdatePlaying(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_F4)) {
        game.CycleLightningColorMode();
        game.Click();
    }

    bool pausePressed = IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1) ||
                        IsKeyPressed(game.settings.keys[static_cast<int>(Action::Pause)]) ||
                        (clicked && CheckCollisionPointRec(mouse, HUD_PAUSE_BTN));
    if (pausePressed) {
        game.TogglePause();
        if (game.paused) {
            pauseFocus = 0;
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
        newRecordAchieved = (game.score > preGameBestScore && game.score > 0);
        if (game.score > 0) {
            scores.Add(game.score, game.GetLinesCleared(),
                       static_cast<int>(game.GetDifficulty()), profileName);
        }
        gameOverFocus = 0;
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

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) ||
        IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        if (pauseFocus == 0) { pauseFocus = 1; game.Click(); }
        else if (pauseFocus == 1) { pauseFocus = 0; game.Click(); }
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        if (pauseFocus <= 1) pauseFocus = 2;
        else if (pauseFocus == 2) pauseFocus = 3;
        else pauseFocus = 0;
        game.Click();
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        if (pauseFocus == 3) pauseFocus = 2;
        else if (pauseFocus == 2) pauseFocus = 0;
        else pauseFocus = 3;
        game.Click();
    }

    const Rectangle rects[4] = {
        PAUSE_BTN_RESUME, PAUSE_BTN_RETRY, PAUSE_BTN_SETTINGS, PAUSE_BTN_MENU
    };
    int triggered = -1;
    for (int i = 0; i < 4; ++i) {
        if (CheckCollisionPointRec(mouse, rects[i])) {
            pauseFocus = i;
            if (clicked) triggered = i;
        }
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = pauseFocus;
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

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) ||
        IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) ||
        IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) ||
        IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        gameOverFocus = 1 - gameOverFocus;
        game.Click();
    }

    int triggered = -1;
    if (CheckCollisionPointRec(mouse, OVER_BTN_RETRY)) {
        gameOverFocus = 0;
        if (clicked) triggered = 0;
    } else if (CheckCollisionPointRec(mouse, OVER_BTN_MENU)) {
        gameOverFocus = 1;
        if (clicked) triggered = 1;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        triggered = gameOverFocus;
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
    int winW = GetScreenWidth();
    Rectangle backBtn = {(winW - 180.0f) * 0.5f, 602.0f, 180.0f, 48.0f};
    Rectangle tabAudio = {winW * 0.5f - 196.0f, 82.0f, 188.0f, 36.0f};
    Rectangle tabKeys  = {winW * 0.5f + 8.0f,   82.0f, 188.0f, 36.0f};

    if (capturingKeyIndex >= 0) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            capturingKeyIndex = -1;
            settingsNotice = "CANCELLED";
            return;
        }
        int key = GetKeyPressed();
        if (key != 0) {
            Settings updated = game.settings;
            if (updated.Bind(static_cast<Action>(capturingKeyIndex), key)) {
                game.SetSettings(updated);
                updated.Save();
                settingsNotice = "KEY SAVED";
                game.Click();
            } else {
                settingsNotice = "KEY IN USE OR RESERVED";
            }
            capturingKeyIndex = -1;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE) || (clicked && CheckCollisionPointRec(mouse, backBtn))) {
        game.OpenMenu();
        state = settingsOrigin;
        return;
    }

    if (IsKeyPressed(KEY_TAB)) {
        settingsTab = 1 - settingsTab;
        settingsNotice.clear();
        game.Click();
    }
    if (clicked && CheckCollisionPointRec(mouse, tabAudio)) {
        settingsTab = 0;
        settingsNotice.clear();
        game.Click();
    } else if (clicked && CheckCollisionPointRec(mouse, tabKeys)) {
        settingsTab = 1;
        settingsNotice.clear();
        game.Click();
    }

    Settings s = game.settings;
    bool changed = false;
    float panelX = (winW - 420.0f) * 0.5f;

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
            Rectangle rowRect = {panelX + 18.0f, 148.0f + r * 64.0f, 384.0f, 52.0f};
            if (CheckCollisionPointRec(mouse, rowRect)) settingsRow = r;
        }

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            Rectangle bgmBar = {panelX + 198.0f, 148.0f + 1 * 64.0f + 13.0f, 176.0f, 26.0f};
            if (CheckCollisionPointRec(mouse, bgmBar)) {
                float ratio = std::clamp((mouse.x - bgmBar.x) / bgmBar.width, 0.0f, 1.0f);
                s.musicVolume = std::round(ratio * 10.0f) / 10.0f;
                if (s.musicVolume > 0.0f) s.music = true;
                changed = true;
            }
            Rectangle sfxBar = {panelX + 198.0f, 148.0f + 3 * 64.0f + 13.0f, 176.0f, 26.0f};
            if (CheckCollisionPointRec(mouse, sfxBar)) {
                float ratio = std::clamp((mouse.x - sfxBar.x) / sfxBar.width, 0.0f, 1.0f);
                s.sfxVolume = std::round(ratio * 10.0f) / 10.0f;
                if (s.sfxVolume > 0.0f) s.effects = true;
                changed = true;
            }
        }

        int dir = 0;
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) dir = -1;
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) dir = 1;
        bool toggle = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);

        if (clicked) {
            for (int r : {0, 2, 4, 5}) {
                Rectangle rowRect = {panelX + 18.0f, 148.0f + r * 64.0f, 384.0f, 52.0f};
                if (CheckCollisionPointRec(mouse, rowRect)) {
                    settingsRow = r;
                    toggle = true;
                }
            }
        }

        if (settingsRow == 0 && (toggle || dir != 0)) { s.music = !s.music; changed = true; }
        else if (settingsRow == 1 && dir != 0) { s.musicVolume = std::clamp(s.musicVolume + dir * 0.1f, 0.0f, 1.0f); changed = true; }
        else if (settingsRow == 2 && (toggle || dir != 0)) { s.effects = !s.effects; changed = true; }
        else if (settingsRow == 3 && dir != 0) { s.sfxVolume = std::clamp(s.sfxVolume + dir * 0.1f, 0.0f, 1.0f); changed = true; }
        else if (settingsRow == 4 && (toggle || dir != 0)) {
            s.track = 1 - s.track;
            game.SetMusicTrack(s.track);
            changed = true;
        }
        else if (settingsRow == 5 && (toggle || dir != 0)) { s.shake = !s.shake; changed = true; }
    } else {
        for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
            Rectangle r = {panelX + 18.0f, 144.0f + i * 42.0f, 384.0f, 36.0f};
            if (clicked && CheckCollisionPointRec(mouse, r)) {
                capturingKeyIndex = i;
                settingsNotice = "PRESS NEW KEY...";
                game.Click();
                return;
            }
        }
        Rectangle resetBtn = {panelX + 90.0f, 492.0f, 240.0f, 36.0f};
        if (clicked && CheckCollisionPointRec(mouse, resetBtn)) {
            Settings defaults{};
            s.keys = defaults.keys;
            settingsNotice = "DEFAULTS RESTORED";
            changed = true;
        }
    }

    if (changed) {
        game.SetSettings(s);
        s.Save();
        if (clicked || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT)) {
            game.Click();
        }
    }
}

void UIManager::UpdateGuide(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_ENTER) ||
        (clicked && CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN))) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::UpdateHighScores(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) ||
        (clicked && CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN))) {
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
        Rectangle tab = {44.0f + i * 130.0f, 78.0f, 122.0f, 36.0f};
        if (clicked && CheckCollisionPointRec(mouse, tab)) {
            scoreFilter = i - 1;
            game.Click();
        }
    }
}

// ============================================================================
// SHARED UI DRAWING HELPERS
// ============================================================================

void UIManager::DrawTextCentered(const std::string& text, Rectangle bounds, float fontSize, Color color) const {
    const Font& font = assets.GetFont();
    float size = fontSize;
    Vector2 measured = MeasureTextEx(font, text.c_str(), size, UI::FONT_SPACING);
    while ((measured.x > bounds.width - 8.0f || measured.y > bounds.height - 2.0f) && size > 7.0f) {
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

void UIManager::DrawModalBackButton(Rectangle bounds, bool hovered, bool pressed, const char* label) const {
    Rectangle r = bounds;
    if (pressed) r.y += 2.0f;
    assets.DrawModalPanel(r);
    assets.DrawSprite(SpriteId::IconBack, {r.x + 14.0f, r.y + (r.height - 24.0f) * 0.5f, 18.0f, 24.0f});
    DrawTextCentered(label, {r.x + 34.0f, r.y, r.width - 44.0f, r.height},
                     UI::FONT_BODY, hovered ? UI::ACCENT_GOLD : UI::CREAM_TITLE);
}

void UIManager::DrawVolumeBar(Rectangle bounds, float value, bool enabled, bool active) const {
    assets.DrawModalPanel(bounds);
    constexpr int SEGS = 10;
    int filled = static_cast<int>(std::lround(std::clamp(value, 0.0f, 1.0f) * SEGS));
    float ix = bounds.x + 8.0f;
    float iy = bounds.y + 6.0f;
    float sw = (bounds.width - 16.0f - (SEGS - 1) * 3.0f) / SEGS;
    float sh = bounds.height - 12.0f;
    for (int i = 0; i < SEGS; ++i) {
        Color c = UI::BG_GRID_LINE;
        if (i < filled) {
            c = !enabled ? UI::TEXT_DIM : (active ? UI::ACCENT_GOLD : UI::ACCENT_CYAN);
        }
        DrawRectangleRec({ix + i * (sw + 3.0f), iy, sw, sh}, c);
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
            DrawSoloGameplay();
            break;
        case ScreenState::Paused:
            DrawSoloGameplay();
            DrawPauseOverlay();
            break;
        case ScreenState::GameOver:
            DrawSoloGameplay();
            DrawGameOverOverlay();
            break;
        case ScreenState::Settings:
            if (settingsOrigin == ScreenState::Paused) {
                DrawSoloGameplay();
                DrawRectangle(0, 0, UI::GAME_WINDOW_WIDTH, UI::GAME_WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
            } else {
                ClearBackground(UI::BG_DEEP);
            }
            DrawSettingsScreen();
            break;
        case ScreenState::Guide:
            ClearBackground(UI::BG_DEEP);
            DrawGuideScreen();
            break;
        case ScreenState::TwoPlayersIntro:
            DrawTwoPlayersIntro();
            break;
        case ScreenState::TwoPlayers:
        case ScreenState::PlayVsAI:
            DrawVersusMatch();
            break;
        case ScreenState::HighScores:
            ClearBackground(UI::BG_DEEP);
            DrawHighScoresScreen();
            break;
    }
}

void UIManager::DrawPortraitBackdrop(bool drawCenterShowcase) const {
    ClearBackground(UI::BG_DEEP);

    // Seamless starry pixel sky across the entire 600x680 canvas (no separated top band)
    float t = static_cast<float>(GetTime());
    for (int i = 0; i < 48; ++i) {
        int sx = (i * 113 + 29) % (UI::MENU_WINDOW_WIDTH - 24) + 12;
        int sy = (i * 157 + 19) % (UI::MENU_WINDOW_HEIGHT - 24) + 12;
        float pulse = 0.40f + 0.60f * std::sin(t * 2.2f + static_cast<float>(i));
        Color sc = (i % 5 == 0) ? Fade(UI::ACCENT_CYAN, pulse * 0.70f)
                                : Fade(UI::CREAM_TITLE, pulse * 0.45f);
        DrawRectangle(sx, sy, 2, 2, sc);
    }

    // Subtle drifting miniature SINGLE TILES in symmetric left/right margins
    for (const BgParticle& p : bgParticles) {
        assets.DrawBlockTile(p.tileId, p.x, p.y, p.size, Fade(WHITE, 0.20f));
    }

    // Centered Multi-Color Pixel Hero Title ("TETRIS" + "TETRIS RETRO") integrated into the unified background
    const char* letters[6] = {"T", "E", "T", "R", "I", "S"};
    const Color letterCols[6] = {
        UI::ACCENT_CYAN, UI::ACCENT_GOLD, UI::ACCENT_PURPLE,
        UI::ACCENT_GREEN, UI::ACCENT_RED, UI::ACCENT_ORANGE
    };
    float heroSize = 40.0f;
    float stepX = 48.0f;
    float startX = (UI::MENU_WINDOW_WIDTH - (5.0f * stepX + 40.0f)) * 0.5f;
    for (int i = 0; i < 6; ++i) {
        float lx = startX + i * stepX;
        float ly = 24.0f + std::floor(std::sin(t * 2.8f + i * 0.55f) * 2.0f);
        DrawTextEx(assets.GetFont(), letters[i], {lx + 3.0f, ly + 4.0f}, heroSize, 1.0f, {8, 10, 18, 255});
        DrawTextEx(assets.GetFont(), letters[i], {lx, ly}, heroSize, 1.0f, letterCols[i]);
    }

    assets.DrawSprite(SpriteId::TitleTetrisRetro,
                      {(UI::MENU_WINDOW_WIDTH - 280.0f) * 0.5f, 76.0f, 280.0f, 28.0f});

    if (drawCenterShowcase) {
        // Symmetrically centered Tetromino Spacecraft & flanking crystals (y = 198..324)
        float bob = std::floor(std::sin(t * 2.4f) * 3.0f);
        float cx = UI::MENU_WINDOW_WIDTH * 0.5f;  // 300.0f
        float cy = 264.0f + bob;

        // Exact mirrored floating Tetromino crystals
        assets.DrawBlockTile(5, cx - 134.0f, 224.0f - bob * 0.5f, 22.0f);
        assets.DrawBlockTile(3, cx + 112.0f, 224.0f + bob * 0.5f, 22.0f);
        assets.DrawBlockTile(4, cx - 100.0f, 276.0f + bob * 0.4f, 16.0f);
        assets.DrawBlockTile(6, cx + 84.0f,  276.0f - bob * 0.4f, 16.0f);

        // Pixel Tetromino Spacecraft built symmetrically around cx
        const float ts = 24.0f;
        assets.DrawBlockTile(7, cx - ts * 0.5f, cy - ts * 1.5f, ts);         // Nose (Red)
        assets.DrawBlockTile(1, cx - ts * 0.5f, cy - ts * 0.5f, ts);         // Core (Orange)
        assets.DrawBlockTile(6, cx - ts * 1.5f, cy - ts * 0.5f, ts);         // Left Wing (Purple)
        assets.DrawBlockTile(2, cx + ts * 0.5f, cy - ts * 0.5f, ts);         // Right Wing (Blue)
        assets.DrawBlockTile(3, cx - ts * 2.5f, cy + ts * 0.5f, ts);         // Outer Left Fin (Cyan)
        assets.DrawBlockTile(3, cx + ts * 1.5f, cy + ts * 0.5f, ts);         // Outer Right Fin (Cyan)
        assets.DrawBlockTile(4, cx - ts * 0.5f, cy + ts * 0.5f, ts);         // Thruster Core (Yellow)

        // Mirrored pixel thruster glow bars
        float flameH = 6.0f + std::floor(std::abs(std::sin(t * 14.0f)) * 7.0f);
        DrawRectangleRec({cx - 9.0f, cy + ts * 1.55f, 6.0f, flameH}, UI::ACCENT_GOLD);
        DrawRectangleRec({cx + 3.0f, cy + ts * 1.55f, 6.0f, flameH}, UI::ACCENT_ORANGE);
    }
}

void UIManager::DrawMainMenu() const {
    DrawPortraitBackdrop(true);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    // Enlarged Profile Name & Top Scores boxes centered symmetrically beneath title
    bool hoverProf = CheckCollisionPointRec(mouse, MENU_PROFILE_CHIP) || editingProfile;
    assets.DrawModalPanel(MENU_PROFILE_CHIP);
    if (editingProfile) {
        DrawRectangleLinesEx(MENU_PROFILE_CHIP, 2.0f, UI::ACCENT_GOLD);
    } else if (hoverProf) {
        DrawRectangleLinesEx(MENU_PROFILE_CHIP, 1.0f, UI::ACCENT_CYAN);
    }
    assets.DrawSprite(SpriteId::IconPerson,
                      {MENU_PROFILE_CHIP.x + 14.0f, MENU_PROFILE_CHIP.y + 13.0f, 24.0f, 28.0f});
    std::string tagText = editingProfile
        ? ("P1: " + profileDraft + (static_cast<int>(GetTime() * 3.0) % 2 == 0 ? "_" : ""))
        : ("P1: " + profileName);
    DrawTextCentered(tagText,
                     {MENU_PROFILE_CHIP.x + 42.0f, MENU_PROFILE_CHIP.y, MENU_PROFILE_CHIP.width - 52.0f, MENU_PROFILE_CHIP.height},
                     UI::FONT_BODY, hoverProf ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    bool hoverScores = CheckCollisionPointRec(mouse, MENU_SCORES_CHIP);
    assets.DrawModalPanel(MENU_SCORES_CHIP);
    if (hoverScores) {
        DrawRectangleLinesEx(MENU_SCORES_CHIP, 1.0f, UI::ACCENT_GOLD);
    }
    assets.DrawSprite(SpriteId::IconStarGold,
                      {MENU_SCORES_CHIP.x + 14.0f, MENU_SCORES_CHIP.y + 14.0f, 26.0f, 26.0f});
    DrawTextCentered("TOP SCORES",
                     {MENU_SCORES_CHIP.x + 44.0f, MENU_SCORES_CHIP.y, MENU_SCORES_CHIP.width - 54.0f, MENU_SCORES_CHIP.height},
                     UI::FONT_BODY, hoverScores ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    // 3 Mode Buttons + Square Mode Icons centered symmetrically
    auto drawModeRow = [&](int idx, SpriteId iconId, SpriteId btnId, Rectangle iconR, Rectangle btnR, Rectangle hitR) {
        bool focused = (menuFocus == idx);
        bool pressed = focused && ((mouseDown && CheckCollisionPointRec(mouse, hitR)) || IsKeyDown(KEY_ENTER));
        Rectangle ir = iconR;
        if (pressed) ir.y += 2.0f;
        assets.DrawSprite(iconId, ir);
        assets.DrawSpriteButton(btnId, btnR, focused, pressed);
    };

    drawModeRow(0, SpriteId::ModeIcon1P, SpriteId::BtnSinglePlayer, MENU_ICON_1P, MENU_BTN_1P, MENU_HIT_1P);
    drawModeRow(1, SpriteId::ModeIcon2P, SpriteId::BtnTwoPlayers,   MENU_ICON_2P, MENU_BTN_2P, MENU_HIT_2P);
    drawModeRow(2, SpriteId::ModeIconAI, SpriteId::BtnPlayVsAI,     MENU_ICON_AI, MENU_BTN_AI, MENU_HIT_AI);

    // Bottom Row: SETTINGS and GUIDE centered symmetrically
    bool setPressed = (menuFocus == 3) && ((mouseDown && CheckCollisionPointRec(mouse, MENU_BTN_SETTINGS)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnSettings, MENU_BTN_SETTINGS, menuFocus == 3, setPressed);

    bool guidePressed = (menuFocus == 4) && ((mouseDown && CheckCollisionPointRec(mouse, MENU_BTN_GUIDE)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnGuide, MENU_BTN_GUIDE, menuFocus == 4, guidePressed);

    DrawTextCentered("ARROWS / ENTER  |  ESC: EXIT",
                     {40.0f, 638.0f, 520.0f, 22.0f}, UI::FONT_TINY, UI::TEXT_DIM);
}

void UIManager::DrawSoloDifficulty() const {
    DrawPortraitBackdrop(false);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::IconStarGold, {148.0f, 134.0f, 24.0f, 24.0f});
    DrawTextCentered("SELECT DIFFICULTY", {178.0f, 132.0f, 244.0f, 28.0f},
                     UI::FONT_BODY, UI::CREAM_TITLE);
    assets.DrawSprite(SpriteId::IconStarGold, {428.0f, 134.0f, 24.0f, 24.0f});

    const char* subtitle = "SINGLE PLAYER GRAVITY SPEED";
    if (pendingMode == ScreenState::PlayVsAI) subtitle = "PLAY VS AI  -  CPU STRENGTH & SPEED";
    DrawTextCentered(subtitle, {70.0f, 166.0f, 460.0f, 18.0f}, UI::FONT_TINY,
                     pendingMode == ScreenState::Playing ? UI::TEXT_MUTED : UI::ACCENT_CYAN);

    const SpriteId btnIds[3] = {SpriteId::BtnEasy, SpriteId::BtnMedium, SpriteId::BtnHard};
    const Difficulty diffs[3] = {Difficulty::Easy, Difficulty::Normal, Difficulty::Hard};

    for (int i = 0; i < 3; ++i) {
        Rectangle r = DifficultyBtnRect(i);
        bool focused = (diffFocus == i);
        bool pressed = focused && ((mouseDown && CheckCollisionPointRec(mouse, r)) || IsKeyDown(KEY_ENTER));
        assets.DrawSpriteButton(btnIds[i], r, focused, pressed);

        // Speed caption underneath each difficulty button
        static const char* versusDesc[3] = {
            "CPU: NOISY HEURISTIC, SLOW HANDS",
            "CPU: GREEDY HEURISTIC",
            "CPU: 2-PIECE LOOKAHEAD, FAST"
        };
        DrawTextCentered(pendingMode == ScreenState::PlayVsAI ? versusDesc[i] : DifficultySpeedDesc(diffs[i]),
                         {70.0f, r.y + r.height + 6.0f, 460.0f, 18.0f},
                         UI::FONT_SMALL, focused ? DifficultyColor(diffs[i]) : UI::TEXT_MUTED);
    }

    bool backFocused = (diffFocus == 3);
    bool backPressed = backFocused && ((mouseDown && CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(PORTRAIT_BACK_BTN, backFocused, backPressed, "BACK [ESC]");
}

void UIManager::DrawSoloGameplay() const {
    ClearBackground(UI::BG_DEEP);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    Vector2 shake = (game.settings.shake && state == ScreenState::Playing)
        ? game.GetShakeOffset()
        : Vector2{0.0f, 0.0f};
    Camera2D cam = {shake, {0.0f, 0.0f}, 0.0f, 1.0f};
    BeginMode2D(cam);

    // 1. Center Playfield (20x10 centered horizontally at x = 150..450)
    game.Draw(&assets);

    // 2. Left Column: HOLD (top) & SCORE / LINES / LEVEL (bottom)
    assets.DrawSprite(SpriteId::FrameHold, HUD_HOLD_FRAME);
    Rectangle holdWell = {
        HUD_HOLD_FRAME.x + 14.0f,
        HUD_HOLD_FRAME.y + 32.0f,
        HUD_HOLD_FRAME.width - 28.0f,
        HUD_HOLD_FRAME.height - 44.0f
    };
    if (game.HasHeldBlock()) {
        Color tint = game.CanHoldBlock() ? WHITE : Fade(WHITE, 0.45f);
        game.GetHeldBlock().DrawCentered(holdWell, &assets, 18.0f, tint);
    } else {
        DrawTextCentered("[" + Settings::KeyName(game.settings.keys[static_cast<int>(Action::Hold)]) + "]",
                         holdWell, UI::FONT_SMALL, UI::TEXT_DIM);
    }

    assets.DrawModalPanel(HUD_INFO_BOX);
    DrawTextLeft("SCORE", HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 22.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(game.score), HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 40.0f, UI::FONT_BODY, UI::CREAM_TITLE);

    DrawTextLeft("LINES", HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 88.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(game.GetLinesCleared()), HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 106.0f, UI::FONT_BODY, UI::TEXT_PRIMARY);

    DrawTextLeft("LEVEL", HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 154.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(game.GetLevel()), HUD_INFO_BOX.x + 14.0f, HUD_INFO_BOX.y + 172.0f, UI::FONT_BODY, UI::ACCENT_GOLD);

    // 3. Right Column: NEXT (top) & PAUSE (bottom)
    assets.DrawSprite(SpriteId::FrameNext, HUD_NEXT_FRAME);
    Rectangle nextWell = {
        HUD_NEXT_FRAME.x + 14.0f,
        HUD_NEXT_FRAME.y + 36.0f,
        HUD_NEXT_FRAME.width - 28.0f,
        HUD_NEXT_FRAME.height - 48.0f
    };
    game.GetNextBlock().DrawCentered(nextWell, &assets, 18.0f);

    bool canInteract = (state == ScreenState::Playing);
    bool hoverPause = canInteract && CheckCollisionPointRec(mouse, HUD_PAUSE_BTN);
    bool pressPause = hoverPause && mouseDown;
    assets.DrawSpriteButton(SpriteId::BtnPause, HUD_PAUSE_BTN, hoverPause, pressPause);

    EndMode2D();
}

void UIManager::DrawPauseOverlay() const {
    DrawRectangle(0, 0, UI::GAME_WINDOW_WIDTH, UI::GAME_WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawModalPanel(PAUSE_MODAL_RECT);
    assets.DrawSprite(SpriteId::TitlePause,
                      {PAUSE_MODAL_RECT.x + (PAUSE_MODAL_RECT.width - 130.0f) * 0.5f,
                       PAUSE_MODAL_RECT.y + 28.0f, 130.0f, 30.0f});

    // START (resume) & RETRY sprite buttons from Sheet 1
    bool pressResume = (pauseFocus == 0) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_RESUME)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnStart, PAUSE_BTN_RESUME, pauseFocus == 0, pressResume);

    bool pressRetry = (pauseFocus == 1) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_RETRY)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnRetry, PAUSE_BTN_RETRY, pauseFocus == 1, pressRetry);

    // Settings & Menu buttons
    assets.DrawModalPanel(PAUSE_BTN_SETTINGS);
    assets.DrawSprite(SpriteId::IconGear, {PAUSE_BTN_SETTINGS.x + 18.0f, PAUSE_BTN_SETTINGS.y + 11.0f, 24.0f, 24.0f});
    DrawTextCentered("SETTINGS",
                     {PAUSE_BTN_SETTINGS.x + 44.0f, PAUSE_BTN_SETTINGS.y, PAUSE_BTN_SETTINGS.width - 54.0f, PAUSE_BTN_SETTINGS.height},
                     UI::FONT_BODY, pauseFocus == 2 ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    bool pressMenu = (pauseFocus == 3) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_MENU)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(PAUSE_BTN_MENU, pauseFocus == 3, pressMenu, "MAIN MENU");

    DrawTextCentered("PRESS P OR ESC TO RESUME",
                     {PAUSE_MODAL_RECT.x, PAUSE_MODAL_RECT.y + 344.0f, PAUSE_MODAL_RECT.width, 22.0f},
                     UI::FONT_TINY, UI::TEXT_MUTED);
}

void UIManager::DrawGameOverOverlay() const {
    DrawRectangle(0, 0, UI::GAME_WINDOW_WIDTH, UI::GAME_WINDOW_HEIGHT, UI::OVERLAY_BACKDROP);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawModalPanel(OVER_MODAL_RECT);
    assets.DrawSprite(SpriteId::TitleGameOver,
                      {OVER_MODAL_RECT.x + (OVER_MODAL_RECT.width - 148.0f) * 0.5f,
                       OVER_MODAL_RECT.y + 24.0f, 148.0f, 94.0f});

    if (newRecordAchieved) {
        DrawTextCentered("NEW HIGH SCORE!",
                         {OVER_MODAL_RECT.x, OVER_MODAL_RECT.y + 128.0f, OVER_MODAL_RECT.width, 20.0f},
                         UI::FONT_SMALL, UI::ACCENT_GOLD);
    }

    DrawTextCentered("FINAL SCORE",
                     {OVER_MODAL_RECT.x, OVER_MODAL_RECT.y + 158.0f, OVER_MODAL_RECT.width, 18.0f},
                     UI::FONT_SMALL, UI::TEXT_MUTED);
    DrawTextCentered(std::to_string(game.score),
                     {OVER_MODAL_RECT.x, OVER_MODAL_RECT.y + 182.0f, OVER_MODAL_RECT.width, 34.0f},
                     UI::FONT_TITLE, UI::CREAM_TITLE);

    int best = std::max(scores.BestFor(profileName), game.score);
    DrawTextCentered("BEST: " + std::to_string(best) + "   |   LINES: " + std::to_string(game.GetLinesCleared()),
                     {OVER_MODAL_RECT.x + 16.0f, OVER_MODAL_RECT.y + 234.0f, OVER_MODAL_RECT.width - 32.0f, 22.0f},
                     UI::FONT_TINY, UI::ACCENT_GOLD);

    bool pressRetry = (gameOverFocus == 0) && ((mouseDown && CheckCollisionPointRec(mouse, OVER_BTN_RETRY)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnRetry, OVER_BTN_RETRY, gameOverFocus == 0, pressRetry);

    bool pressMenu = (gameOverFocus == 1) && ((mouseDown && CheckCollisionPointRec(mouse, OVER_BTN_MENU)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(OVER_BTN_MENU, gameOverFocus == 1, pressMenu, "MENU");
}

void UIManager::DrawSettingsScreen() const {
    int winW = GetScreenWidth();
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::IconGear, {winW * 0.5f - 102.0f, 28.0f, 28.0f, 28.0f});
    DrawTextCentered("SETTINGS", {winW * 0.5f - 68.0f, 26.0f, 176.0f, 32.0f},
                     UI::FONT_HEADING, UI::CREAM_TITLE);

    float panelX = (winW - 420.0f) * 0.5f;
    Rectangle mainBox = {panelX, 130.0f, 420.0f, 444.0f};
    assets.DrawModalPanel(mainBox);

    Rectangle tabAudio = {winW * 0.5f - 196.0f, 82.0f, 188.0f, 36.0f};
    Rectangle tabKeys  = {winW * 0.5f + 8.0f,   82.0f, 188.0f, 36.0f};
    assets.DrawModalPanel(tabAudio);
    DrawTextCentered("AUDIO & FX", tabAudio, UI::FONT_SMALL,
                     settingsTab == 0 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);
    assets.DrawModalPanel(tabKeys);
    DrawTextCentered("CONTROLS", tabKeys, UI::FONT_SMALL,
                     settingsTab == 1 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    const Settings& s = game.settings;
    if (settingsTab == 0) {
        const char* names[6] = {"MUSIC", "BGM VOL", "SFX", "SFX VOL", "TRACK", "SHAKE"};
        for (int r = 0; r < 6; ++r) {
            Rectangle row = {panelX + 18.0f, 148.0f + r * 64.0f, 384.0f, 52.0f};
            bool active = (settingsRow == r);
            DrawRectangleLinesEx(row, 1.0f, active ? UI::ACCENT_GOLD : UI::BG_GRID_LINE);
            DrawTextLeft(names[r], row.x + 16.0f, row.y + 19.0f, UI::FONT_SMALL,
                         active ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

            if (r == 0) {
                DrawTextLeft(s.music ? "ON" : "OFF", row.x + 280.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.music ? UI::ACCENT_GREEN : UI::ACCENT_RED);
            } else if (r == 1) {
                DrawVolumeBar({panelX + 198.0f, row.y + 13.0f, 176.0f, 26.0f}, s.musicVolume, s.music, active);
            } else if (r == 2) {
                DrawTextLeft(s.effects ? "ON" : "OFF", row.x + 280.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.effects ? UI::ACCENT_GREEN : UI::ACCENT_RED);
            } else if (r == 3) {
                DrawVolumeBar({panelX + 198.0f, row.y + 13.0f, 176.0f, 26.0f}, s.sfxVolume, s.effects, active);
            } else if (r == 4) {
                DrawTextLeft(s.track == 0 ? "CRAZY" : "OVERWORLD", row.x + 234.0f, row.y + 20.0f,
                             UI::FONT_SMALL, UI::ACCENT_CYAN);
            } else if (r == 5) {
                DrawTextLeft(s.shake ? "ON" : "OFF", row.x + 280.0f, row.y + 18.0f,
                             UI::FONT_BODY, s.shake ? UI::ACCENT_GREEN : UI::TEXT_MUTED);
            }
        }
    } else {
        for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
            Rectangle row = {panelX + 18.0f, 144.0f + i * 42.0f, 384.0f, 36.0f};
            bool cap = (capturingKeyIndex == i);
            bool hov = CheckCollisionPointRec(mouse, row);
            DrawRectangleLinesEx(row, 1.0f, (cap || hov) ? UI::ACCENT_GOLD : UI::BG_GRID_LINE);
            DrawTextLeft(Settings::ActionName(static_cast<Action>(i)), row.x + 14.0f, row.y + 12.0f,
                         UI::FONT_TINY, UI::TEXT_MUTED);
            DrawTextLeft(cap ? "PRESS KEY..." : Settings::KeyName(s.keys[i]),
                         row.x + 250.0f, row.y + 11.0f, UI::FONT_SMALL,
                         cap ? UI::ACCENT_GREEN : UI::CREAM_TITLE);
        }

        Rectangle resetBtn = {panelX + 90.0f, 492.0f, 240.0f, 36.0f};
        assets.DrawModalPanel(resetBtn);
        DrawTextCentered("RESET KEYS", resetBtn, UI::FONT_SMALL, UI::CREAM_TITLE);

        if (!settingsNotice.empty()) {
            DrawTextCentered(settingsNotice, {panelX, 538.0f, 420.0f, 18.0f}, UI::FONT_TINY, UI::ACCENT_CYAN);
        }
    }

    Rectangle backBtn = {(winW - 180.0f) * 0.5f, 602.0f, 180.0f, 48.0f};
    bool hoverBack = CheckCollisionPointRec(mouse, backBtn);
    DrawModalBackButton(backBtn, hoverBack, hoverBack && mouseDown, "BACK [ESC]");
}

void UIManager::DrawGuideScreen() const {
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::TitleTetrisRetro,
                      {(UI::MENU_WINDOW_WIDTH - 260.0f) * 0.5f, 18.0f, 260.0f, 26.0f});
    assets.DrawSprite(SpriteId::IconQuestion, {208.0f, 54.0f, 24.0f, 28.0f});
    DrawTextLeft("HOW TO PLAY", 242.0f, 60.0f, UI::FONT_BODY, UI::CREAM_TITLE);

    // Controls Panel
    Rectangle ctrlPanel = {40.0f, 96.0f, 520.0f, 214.0f};
    assets.DrawModalPanel(ctrlPanel);
    DrawTextCentered("CONTROLS", {ctrlPanel.x, ctrlPanel.y + 14.0f, ctrlPanel.width, 18.0f},
                     UI::FONT_SMALL, UI::ACCENT_CYAN);

    const char* keys[6] = {"LEFT / RIGHT / AD", "UP / W  &  Z", "DOWN / S", "SPACE", "C", "P / ESC"};
    const char* acts[6] = {"MOVE", "ROTATE", "SOFT DROP", "HARD DROP", "HOLD", "PAUSE"};
    for (int i = 0; i < 6; ++i) {
        float ry = ctrlPanel.y + 44.0f + i * 26.0f;
        DrawTextLeft(keys[i], ctrlPanel.x + 34.0f, ry, UI::FONT_TINY, UI::ACCENT_GOLD);
        DrawTextLeft(acts[i], ctrlPanel.x + 324.0f, ry, UI::FONT_TINY, UI::TEXT_PRIMARY);
    }

    // Blocks & Ghost Showcase + Scoring Panel
    Rectangle scorePanel = {40.0f, 324.0f, 520.0f, 256.0f};
    assets.DrawModalPanel(scorePanel);
    DrawTextCentered("TILES, GHOST & SCORING",
                     {scorePanel.x, scorePanel.y + 14.0f, scorePanel.width, 18.0f},
                     UI::FONT_SMALL, UI::ACCENT_GOLD);

    // Display all 7 SINGLE TILES + GHOST tile centered across 520px
    float startTilesX = scorePanel.x + (scorePanel.width - (7 * 46.0f + 32.0f)) * 0.5f;
    for (int i = 1; i <= 7; ++i) {
        assets.DrawBlockTile(i, startTilesX + (i - 1) * 46.0f, scorePanel.y + 42.0f, 32.0f);
    }
    assets.DrawGhostTile(3, startTilesX + 7 * 46.0f, scorePanel.y + 42.0f, 32.0f);

    DrawTextLeft("1 LINE    +100",       scorePanel.x + 42.0f,  scorePanel.y + 94.0f,  UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("2 LINES   +300",       scorePanel.x + 286.0f, scorePanel.y + 94.0f,  UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("3 LINES   +500",       scorePanel.x + 42.0f,  scorePanel.y + 122.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("TETRIS    +800",       scorePanel.x + 286.0f, scorePanel.y + 122.0f, UI::FONT_TINY, UI::ACCENT_GOLD);
    DrawTextLeft("T-SPIN    +400..1600", scorePanel.x + 42.0f,  scorePanel.y + 150.0f, UI::FONT_TINY, UI::ACCENT_PURPLE);
    DrawTextLeft("B2B       +50%",       scorePanel.x + 42.0f,  scorePanel.y + 178.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawTextLeft("COMBO     +50 X",      scorePanel.x + 286.0f, scorePanel.y + 178.0f, UI::FONT_TINY, UI::ACCENT_GREEN);
    DrawTextCentered("EVERY 5 LINES = LEVEL UP & FASTER DROP",
                     {scorePanel.x + 16.0f, scorePanel.y + 216.0f, scorePanel.width - 32.0f, 20.0f},
                     UI::FONT_TINY, UI::TEXT_MUTED);

    bool hoverBack = CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN);
    DrawModalBackButton(PORTRAIT_BACK_BTN, hoverBack, hoverBack && mouseDown, "BACK [ESC]");
}

void UIManager::DrawHighScoresScreen() const {
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::IconStarGold, {134.0f, 26.0f, 26.0f, 26.0f});
    DrawTextCentered("TOP 10 HIGH SCORES", {164.0f, 24.0f, 272.0f, 30.0f},
                     UI::FONT_BODY, UI::CREAM_TITLE);
    assets.DrawSprite(SpriteId::IconStarGold, {440.0f, 26.0f, 26.0f, 26.0f});

    const char* filters[4] = {"ALL", "EASY", "MED", "HARD"};
    for (int i = 0; i < 4; ++i) {
        Rectangle tab = {44.0f + i * 130.0f, 78.0f, 122.0f, 36.0f};
        assets.DrawModalPanel(tab);
        DrawTextCentered(filters[i], tab, UI::FONT_SMALL,
                         (scoreFilter == i - 1) ? UI::ACCENT_GOLD : UI::TEXT_MUTED);
    }

    Rectangle board = {40.0f, 128.0f, 520.0f, 452.0f};
    assets.DrawModalPanel(board);

    DrawTextLeft("#",     board.x + 24.0f,  board.y + 18.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawTextLeft("NAME",  board.x + 70.0f,  board.y + 18.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawTextLeft("SCORE", board.x + 244.0f, board.y + 18.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawTextLeft("MODE",  board.x + 354.0f, board.y + 18.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawTextLeft("LINES", board.x + 444.0f, board.y + 18.0f, UI::FONT_TINY, UI::ACCENT_CYAN);
    DrawRectangleRec({board.x + 18.0f, board.y + 38.0f, board.width - 36.0f, 2.0f}, UI::BG_GRID_LINE);

    const auto list = scores.Top(scoreFilter);
    if (list.empty()) {
        DrawTextCentered("NO SCORES YET", board, UI::FONT_BODY, UI::TEXT_DIM);
    } else {
        for (std::size_t i = 0; i < list.size() && i < 10; ++i) {
            float ry = board.y + 52.0f + static_cast<float>(i) * 38.0f;
            Color col = (i == 0) ? UI::ACCENT_GOLD : UI::TEXT_PRIMARY;
            DrawTextLeft(std::to_string(i + 1) + ".", board.x + 24.0f, ry, UI::FONT_SMALL, col);
            DrawTextLeft(list[i].name, board.x + 70.0f, ry, UI::FONT_SMALL, col);
            DrawTextLeft(std::to_string(list[i].score), board.x + 244.0f, ry, UI::FONT_SMALL, col);
            DrawTextLeft(DifficultyLabel(static_cast<Difficulty>(list[i].difficulty)),
                         board.x + 354.0f, ry, UI::FONT_TINY, UI::TEXT_MUTED);
            DrawTextLeft(std::to_string(list[i].lines), board.x + 444.0f, ry, UI::FONT_SMALL, UI::TEXT_MUTED);
        }
    }

    bool hoverBack = CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN);
    DrawModalBackButton(PORTRAIT_BACK_BTN, hoverBack, hoverBack && mouseDown, "BACK [ESC]");
}



// ============================================================================
// VERSUS SCREENS: PLAY VS AI & TWO PLAYERS (dùng chung lớp cơ sở VersusMatch)
// ============================================================================

void UIManager::UpdateVersusMatch(Vector2 mouse, bool clicked) {
    VersusMatch* match = ActiveMatch();
    bool twoPlayers = (state == ScreenState::TwoPlayers);

    // Ở chế độ 2 người chỉ Esc/F1 tạm dừng, tránh trùng phím của P1/P2
    bool pauseKey = IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1) ||
                    (!twoPlayers && IsKeyPressed(game.settings.keys[static_cast<int>(Action::Pause)]));

    // --- Màn kết quả: REMATCH / MENU ---
    if (match->IsOver()) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            LeaveVersusToMenu();
            return;
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            versusFocus = 1 - versusFocus;
            game.Click();
        }
        int triggered = -1;
        if (CheckCollisionPointRec(mouse, VS_BTN_MIDDLE)) {
            versusFocus = 0;
            if (clicked) triggered = 0;
        } else if (CheckCollisionPointRec(mouse, VS_BTN_BOTTOM)) {
            versusFocus = 1;
            if (clicked) triggered = 1;
        }
        if (IsKeyPressed(KEY_ENTER)) triggered = versusFocus;

        if (triggered == 0) {
            game.Click();
            StartMatch(state, match->GetDifficulty());
        } else if (triggered == 1) {
            LeaveVersusToMenu();
        }
        return;
    }

    // --- Tạm dừng: RESUME / RESTART / MENU ---
    if (match->IsPaused()) {
        if (pauseKey) {
            match->TogglePause();
            return;
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            versusFocus = (versusFocus + 1) % 3;
            game.Click();
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            versusFocus = (versusFocus + 2) % 3;
            game.Click();
        }
        const Rectangle buttons[3] = {VS_BTN_TOP, VS_BTN_MIDDLE, VS_BTN_BOTTOM};
        int triggered = -1;
        for (int i = 0; i < 3; ++i) {
            if (CheckCollisionPointRec(mouse, buttons[i])) {
                versusFocus = i;
                if (clicked) triggered = i;
            }
        }
        if (IsKeyPressed(KEY_ENTER)) triggered = versusFocus;

        if (triggered == 0) {
            game.Click();
            match->TogglePause();
        } else if (triggered == 1) {
            game.Click();
            StartMatch(state, match->GetDifficulty());
        } else if (triggered == 2) {
            LeaveVersusToMenu();
        }
        return;
    }

    // --- Đang đấu ---
    if (IsKeyPressed(KEY_F4)) {
        game.CycleLightningColorMode();
        match->RightGame().CycleLightningColorMode();
        game.Click();
    }
    if (pauseKey) {
        match->TogglePause();
        versusFocus = 0;
        game.OpenMenu();
        return;
    }
    if (IsKeyPressed(KEY_F2)) {
        LeaveVersusToMenu();
        return;
    }

    match->Update();

    if (match->IsOver()) {
        PauseMusicStream(game.music);
        game.OpenMenu();
        versusFocus = 0;
    }
}

void UIManager::DrawPanelButton(Rectangle bounds, const char* label, bool focused, bool pressed) const {
    Rectangle r = bounds;
    if (pressed) r.y += 2.0f;
    assets.DrawModalPanel(r);
    DrawTextCentered(label, r, UI::FONT_BODY, focused ? UI::ACCENT_GOLD : UI::CREAM_TITLE);
}

void UIManager::DrawVersusMatch() const {
    ClearBackground(UI::BG_DEEP);
    VersusMatch* match = ActiveMatch();
    Game& leftBoard = match->LeftGame();
    Game& rightBoard = match->RightGame();
    bool live = !match->IsPaused() && !match->IsOver();

    // Mỗi bàn rung hình riêng theo Settings của bàn đó
    for (Game* board : {&leftBoard, &rightBoard}) {
        Vector2 shake = (board->settings.shake && live) ? board->GetShakeOffset() : Vector2{0.0f, 0.0f};
        Camera2D cam = {shake, {0.0f, 0.0f}, 0.0f, 1.0f};
        BeginMode2D(cam);
        board->Draw(&assets);
        EndMode2D();
    }

    VersusSideHud leftHud;
    leftHud.x = 14.0f;
    leftHud.board = &leftBoard;
    leftHud.garbageSent = match->GarbageSentByLeft();
    leftHud.icon = SpriteId::IconPerson;

    VersusSideHud rightHud;
    rightHud.x = 794.0f;
    rightHud.board = &rightBoard;
    rightHud.garbageSent = match->GarbageSentByRight();

    if (state == ScreenState::PlayVsAI) {
        leftHud.showHold = true;
        leftHud.name = profileName;
        leftHud.role = "YOU";
        leftHud.roleColor = UI::ACCENT_CYAN;

        Difficulty diff = match->GetDifficulty();
        rightHud.name = "CPU";
        rightHud.role = DifficultyLabel(diff);
        rightHud.roleColor = DifficultyColor(diff);
        rightHud.icon = SpriteId::IconRobot;
        rightHud.thinking = live && aiMatch->Bot().IsThinking();
        rightHud.hints = {"ESC / " + Settings::KeyName(game.settings.keys[static_cast<int>(Action::Pause)]),
                          "PAUSE"};
    } else {
        leftHud.name = "PLAYER 1";
        leftHud.role = "P1";
        leftHud.roleColor = UI::ACCENT_CYAN;

        rightHud.name = "PLAYER 2";
        rightHud.role = "P2";
        rightHud.roleColor = UI::ACCENT_ORANGE;
        rightHud.icon = SpriteId::IconPerson;
    }

    DrawVersusSideHud(leftHud);
    DrawVersusSideHud(rightHud);

    if (match->IsOver()) {
        DrawVersusResultOverlay();
    } else if (match->IsPaused()) {
        DrawVersusPauseOverlay();
    }
}

void UIManager::DrawVersusSideHud(const VersusSideHud& hud) const {
    const Game& board = *hud.board;
    const float w = 112.0f;

    // Có HOLD: HOLD / NEXT / INFO / TAG. Không HOLD: NEXT / INFO / TAG / HINT
    Rectangle holdFrame = {hud.x, 40.0f, w, 126.0f};
    Rectangle nextFrame = hud.showHold ? Rectangle{hud.x, 180.0f, w, 134.0f} : Rectangle{hud.x, 40.0f, w, 134.0f};
    Rectangle info      = hud.showHold ? Rectangle{hud.x, 328.0f, w, 212.0f} : Rectangle{hud.x, 188.0f, w, 212.0f};
    Rectangle tag       = hud.showHold ? Rectangle{hud.x, 554.0f, w, 96.0f}  : Rectangle{hud.x, 414.0f, w, 126.0f};
    Rectangle hintBox   = {hud.x, 554.0f, w, 96.0f};

    if (hud.showHold) {
        assets.DrawSprite(SpriteId::FrameHold, holdFrame);
        Rectangle holdWell = {holdFrame.x + 14.0f, holdFrame.y + 32.0f,
                              holdFrame.width - 28.0f, holdFrame.height - 44.0f};
        if (board.HasHeldBlock()) {
            Color tint = board.CanHoldBlock() ? WHITE : Fade(WHITE, 0.45f);
            board.GetHeldBlock().DrawCentered(holdWell, &assets, 18.0f, tint);
        } else {
            DrawTextCentered("[" + Settings::KeyName(board.settings.keys[static_cast<int>(Action::Hold)]) + "]",
                             holdWell, UI::FONT_SMALL, UI::TEXT_DIM);
        }
    }

    // NEXT
    assets.DrawSprite(SpriteId::FrameNext, nextFrame);
    Rectangle nextWell = {nextFrame.x + 14.0f, nextFrame.y + 36.0f,
                          nextFrame.width - 28.0f, nextFrame.height - 48.0f};
    board.GetNextBlock().DrawCentered(nextWell, &assets, 18.0f);

    // SCORE / LINES / SENT / INCOMING
    assets.DrawModalPanel(info);
    DrawTextLeft("SCORE", info.x + 14.0f, info.y + 18.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(board.score), info.x + 14.0f, info.y + 34.0f, UI::FONT_BODY, UI::CREAM_TITLE);
    DrawTextLeft("LINES", info.x + 14.0f, info.y + 66.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(board.GetLinesCleared()), info.x + 14.0f, info.y + 82.0f, UI::FONT_BODY, UI::TEXT_PRIMARY);
    DrawTextLeft("SENT", info.x + 14.0f, info.y + 114.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(hud.garbageSent), info.x + 14.0f, info.y + 130.0f, UI::FONT_BODY, UI::ACCENT_GREEN);
    int incoming = board.GetPendingGarbage();
    DrawTextLeft("INCOMING", info.x + 14.0f, info.y + 162.0f, UI::FONT_TINY, UI::TEXT_MUTED);
    DrawTextLeft(std::to_string(incoming), info.x + 14.0f, info.y + 178.0f, UI::FONT_BODY,
                 incoming > 0 ? UI::ACCENT_RED : UI::TEXT_DIM);

    // Thẻ tên
    assets.DrawModalPanel(tag);
    assets.DrawSprite(hud.icon, {tag.x + (w - 26.0f) * 0.5f, tag.y + 12.0f, 26.0f, 28.0f});
    DrawTextCentered(hud.name, {tag.x + 4.0f, tag.y + 46.0f, w - 8.0f, 18.0f}, UI::FONT_SMALL, UI::CREAM_TITLE);
    DrawTextCentered(hud.role, {tag.x, tag.y + 68.0f, w, 16.0f}, UI::FONT_TINY, hud.roleColor);
    if (hud.thinking && static_cast<int>(GetTime() * 4.0) % 2 == 0) {
        DrawTextCentered("THINKING", {tag.x, tag.y + 94.0f, w, 16.0f}, UI::FONT_TINY, UI::ACCENT_CYAN);
    }

    // Gợi ý phím
    if (!hud.showHold && !hud.hints.empty()) {
        assets.DrawModalPanel(hintBox);
        float lineH = 18.0f;
        float startY = hintBox.y + (hintBox.height - lineH * hud.hints.size()) * 0.5f;
        for (std::size_t i = 0; i < hud.hints.size(); ++i) {
            DrawTextCentered(hud.hints[i], {hintBox.x + 4.0f, startY + i * lineH, w - 8.0f, lineH},
                             UI::FONT_TINY, i == 0 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);
        }
    }
}

void UIManager::DrawVersusPauseOverlay() const {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), UI::OVERLAY_BACKDROP);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    VersusMatch* match = ActiveMatch();
    bool vsAi = (state == ScreenState::PlayVsAI);

    assets.DrawModalPanel(VS_MODAL);
    assets.DrawSprite(SpriteId::TitlePause,
                      {VS_MODAL.x + (VS_MODAL.width - 130.0f) * 0.5f, VS_MODAL.y + 30.0f, 130.0f, 30.0f});

    std::string tally = std::string(vsAi ? "YOU " : "P1 ") + std::to_string(match->LeftGame().score) +
                        (vsAi ? "  |  CPU " : "  |  P2 ") + std::to_string(match->RightGame().score);
    DrawTextCentered(tally, {VS_MODAL.x + 16.0f, VS_MODAL.y + 90.0f, VS_MODAL.width - 32.0f, 20.0f},
                     UI::FONT_SMALL, UI::CREAM_TITLE);
    if (vsAi) {
        DrawTextCentered(std::string("CPU LEVEL: ") + DifficultyLabel(match->GetDifficulty()),
                         {VS_MODAL.x + 16.0f, VS_MODAL.y + 120.0f, VS_MODAL.width - 32.0f, 18.0f},
                         UI::FONT_TINY, DifficultyColor(match->GetDifficulty()));
    }

    auto pressed = [&](int idx, Rectangle r) {
        return versusFocus == idx && ((mouseDown && CheckCollisionPointRec(mouse, r)) || IsKeyDown(KEY_ENTER));
    };
    DrawPanelButton(VS_BTN_TOP, "RESUME", versusFocus == 0, pressed(0, VS_BTN_TOP));
    DrawPanelButton(VS_BTN_MIDDLE, "RESTART", versusFocus == 1, pressed(1, VS_BTN_MIDDLE));
    DrawModalBackButton(VS_BTN_BOTTOM, versusFocus == 2, pressed(2, VS_BTN_BOTTOM), "MAIN MENU");
}

void UIManager::DrawVersusResultOverlay() const {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), UI::OVERLAY_BACKDROP);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    VersusMatch* match = ActiveMatch();
    Game& leftBoard = match->LeftGame();
    Game& rightBoard = match->RightGame();
    bool vsAi = (state == ScreenState::PlayVsAI);

    assets.DrawModalPanel(VS_MODAL);

    const char* title = "DRAW";
    Color titleColor = UI::CREAM_TITLE;
    if (match->GetResult() == MatchResult::LeftWins) {
        title = vsAi ? "YOU WIN!" : "P1 WINS!";
        titleColor = UI::ACCENT_GOLD;
    } else if (match->GetResult() == MatchResult::RightWins) {
        title = vsAi ? "CPU WINS" : "P2 WINS!";
        titleColor = vsAi ? UI::ACCENT_RED : UI::ACCENT_GOLD;
    }
    DrawTextCentered(title, {VS_MODAL.x, VS_MODAL.y + 30.0f, VS_MODAL.width, 36.0f}, UI::FONT_TITLE, titleColor);

    int seconds = static_cast<int>(match->GetElapsedSeconds());
    char timeText[32];
    std::snprintf(timeText, sizeof(timeText), "TIME %d:%02d", seconds / 60, seconds % 60);
    DrawTextCentered(timeText, {VS_MODAL.x, VS_MODAL.y + 80.0f, VS_MODAL.width, 18.0f},
                     UI::FONT_TINY, UI::TEXT_MUTED);

    float col1 = VS_MODAL.x + 40.0f;
    float col2 = VS_MODAL.x + 210.0f;
    float rowY = VS_MODAL.y + 112.0f;
    DrawTextLeft(vsAi ? "YOU" : "P1", col1, rowY, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft(vsAi ? "CPU" : "P2", col2, rowY, UI::FONT_SMALL, vsAi ? UI::ACCENT_RED : UI::ACCENT_ORANGE);
    DrawTextLeft("SCORE " + std::to_string(leftBoard.score), col1, rowY + 24.0f, UI::FONT_TINY, UI::CREAM_TITLE);
    DrawTextLeft("SCORE " + std::to_string(rightBoard.score), col2, rowY + 24.0f, UI::FONT_TINY, UI::CREAM_TITLE);
    DrawTextLeft("LINES " + std::to_string(leftBoard.GetLinesCleared()), col1, rowY + 44.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("LINES " + std::to_string(rightBoard.GetLinesCleared()), col2, rowY + 44.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
    DrawTextLeft("SENT  " + std::to_string(match->GarbageSentByLeft()), col1, rowY + 64.0f, UI::FONT_TINY, UI::ACCENT_GREEN);
    DrawTextLeft("SENT  " + std::to_string(match->GarbageSentByRight()), col2, rowY + 64.0f, UI::FONT_TINY, UI::ACCENT_GREEN);

    auto pressed = [&](int idx, Rectangle r) {
        return versusFocus == idx && ((mouseDown && CheckCollisionPointRec(mouse, r)) || IsKeyDown(KEY_ENTER));
    };
    DrawPanelButton(VS_BTN_MIDDLE, "REMATCH", versusFocus == 0, pressed(0, VS_BTN_MIDDLE));
    DrawModalBackButton(VS_BTN_BOTTOM, versusFocus == 1, pressed(1, VS_BTN_BOTTOM), "MAIN MENU");
}

// ============================================================================
// TWO PLAYERS CONTROLS INTRO (hiện khi chọn chế độ 2 người)
// ============================================================================

void UIManager::UpdateTwoPlayersIntro(Vector2 mouse, bool clicked) {
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
        return;
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        introFocus = 1 - introFocus;
        game.Click();
    }

    int triggered = -1;
    if (CheckCollisionPointRec(mouse, INTRO_BTN_START)) {
        introFocus = 0;
        if (clicked) triggered = 0;
    } else if (CheckCollisionPointRec(mouse, INTRO_BTN_BACK)) {
        introFocus = 1;
        if (clicked) triggered = 1;
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) triggered = introFocus;

    if (triggered == 0) {
        // Vào trận ngay: tốc độ gốc Medium, tăng theo level cao nhất của hai bên
        game.Click();
        StartMatch(ScreenState::TwoPlayers, TwoPlayerMatch::BASE_SPEED);
    } else if (triggered == 1) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::DrawTwoPlayersIntro() const {
    DrawPortraitBackdrop(false);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::ModeIcon2P, {152.0f, 112.0f, 28.0f, 28.0f});
    DrawTextCentered("TWO PLAYERS - CONTROLS", {186.0f, 112.0f, 262.0f, 28.0f}, UI::FONT_BODY, UI::CREAM_TITLE);

    const Action actions[5] = {Action::Left, Action::Right, Action::Down, Action::Rotate, Action::Drop};
    const char* actionNames[5] = {"MOVE LEFT", "MOVE RIGHT", "SOFT DROP", "ROTATE", "HARD DROP"};

    auto drawPlayerPanel = [&](Rectangle panel, const char* title, const char* subtitle,
                               Color accent, const ControlScheme& controls) {
        assets.DrawModalPanel(panel);
        assets.DrawSprite(SpriteId::IconPerson, {panel.x + 22.0f, panel.y + 16.0f, 22.0f, 26.0f});
        DrawTextLeft(title, panel.x + 54.0f, panel.y + 18.0f, UI::FONT_BODY, accent);
        DrawTextLeft(subtitle, panel.x + 54.0f, panel.y + 34.0f, UI::FONT_TINY, UI::TEXT_MUTED);
        DrawRectangleRec({panel.x + 16.0f, panel.y + 54.0f, panel.width - 32.0f, 2.0f}, UI::BG_GRID_LINE);

        for (int i = 0; i < 5; ++i) {
            float rowY = panel.y + 68.0f + i * 32.0f;
            DrawTextLeft(actionNames[i], panel.x + 20.0f, rowY + 6.0f, UI::FONT_TINY, UI::TEXT_PRIMARY);
            Rectangle keyCap = {panel.x + panel.width - 92.0f, rowY, 74.0f, 22.0f};
            DrawRectangleRec(keyCap, UI::BG_DEEP);
            DrawRectangleLinesEx(keyCap, 1.0f, accent);
            DrawTextCentered(controls.KeyLabel(actions[i]), keyCap, UI::FONT_TINY, UI::ACCENT_GOLD);
        }
    };

    drawPlayerPanel(INTRO_PANEL_P1, "PLAYER 1", "LEFT BOARD", UI::ACCENT_CYAN, duoMatch->PlayerOneControls());
    drawPlayerPanel(INTRO_PANEL_P2, "PLAYER 2", "RIGHT BOARD", UI::ACCENT_ORANGE, duoMatch->PlayerTwoControls());

    // Luật chung của trận đấu
    assets.DrawModalPanel(INTRO_RULES);
    DrawTextCentered("MATCH RULES", {INTRO_RULES.x, INTRO_RULES.y + 12.0f, INTRO_RULES.width, 16.0f},
                     UI::FONT_SMALL, UI::ACCENT_GOLD);
    const char* rules[4] = {
        "CLEAR 2+ LINES TO SEND GARBAGE TO YOUR RIVAL",
        "SPEED RISES WHEN EITHER PLAYER LEVELS UP",
        "TOP OUT AND YOU LOSE THE ROUND",
        "ESC: PAUSE THE MATCH"
    };
    for (int i = 0; i < 4; ++i) {
        DrawTextCentered(rules[i], {INTRO_RULES.x + 12.0f, INTRO_RULES.y + 36.0f + i * 19.0f,
                                    INTRO_RULES.width - 24.0f, 16.0f},
                         UI::FONT_TINY, i == 3 ? UI::ACCENT_CYAN : UI::TEXT_MUTED);
    }

    bool startPressed = introFocus == 0 &&
        ((mouseDown && CheckCollisionPointRec(mouse, INTRO_BTN_START)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnStart, INTRO_BTN_START, introFocus == 0, startPressed);

    bool backPressed = introFocus == 1 &&
        ((mouseDown && CheckCollisionPointRec(mouse, INTRO_BTN_BACK)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(INTRO_BTN_BACK, introFocus == 1, backPressed, "BACK");

    DrawTextCentered("ENTER: START  |  ESC: BACK", {40.0f, 638.0f, 520.0f, 22.0f}, UI::FONT_TINY, UI::TEXT_DIM);
}
