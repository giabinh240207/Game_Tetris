#include "UIManager.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <ctime>
#include "PlayerProfile.h"
#include "colors.h"

namespace {

// ============================================================================
// 520 x 600 COMPACT ARCADE MENU GEOMETRY
// ============================================================================
constexpr float MENU_TITLE_Y = 24.0f;
constexpr Rectangle MENU_PROFILE_CHIP = {44.0f,  108.0f, 208.0f, 46.0f};
constexpr Rectangle MENU_SCORES_CHIP  = {268.0f, 108.0f, 208.0f, 46.0f};

// Mode Rows (50 + 10 + 216 = 276px -> centered at x = 122..398 inside 520px)
constexpr float MODE_ICON_X = 122.0f;
constexpr float MODE_ICON_W = 50.0f;
constexpr float MODE_ICON_H = 52.0f;
constexpr float MODE_BTN_X  = 182.0f;
constexpr float MODE_BTN_W  = 216.0f;
constexpr float MODE_BTN_H  = 52.0f;

constexpr Rectangle MENU_ICON_1P = {MODE_ICON_X, 250.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_1P  = {MODE_BTN_X,  250.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_1P  = {MODE_ICON_X, 250.0f, MODE_ICON_W + 10.0f + MODE_BTN_W, MODE_BTN_H};

constexpr Rectangle MENU_ICON_2P = {MODE_ICON_X, 312.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_2P  = {MODE_BTN_X,  312.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_2P  = {MODE_ICON_X, 312.0f, MODE_ICON_W + 10.0f + MODE_BTN_W, MODE_BTN_H};

constexpr Rectangle MENU_ICON_AI = {MODE_ICON_X, 374.0f, MODE_ICON_W, MODE_ICON_H};
constexpr Rectangle MENU_BTN_AI  = {MODE_BTN_X,  374.0f, MODE_BTN_W,  MODE_BTN_H};
constexpr Rectangle MENU_HIT_AI  = {MODE_ICON_X, 374.0f, MODE_ICON_W + 10.0f + MODE_BTN_W, MODE_BTN_H};

// Settings & Guide aligned with Mode Rows (132 + 12 + 132 = 276px -> x = 122..398)
constexpr Rectangle MENU_BTN_SETTINGS = {122.0f, 442.0f, 132.0f, 54.0f};
constexpr Rectangle MENU_BTN_GUIDE    = {266.0f, 442.0f, 132.0f, 54.0f};

// ============================================================================
// 520 x 600 DIFFICULTY & SHARED SUBSCREEN GEOMETRY
// ============================================================================
constexpr Rectangle DIFF_BTN_EASY   = {194.0f, 118.0f, 132.0f, 70.0f};
constexpr Rectangle DIFF_BTN_MEDIUM = {187.0f, 232.0f, 146.0f, 70.0f};
constexpr Rectangle DIFF_BTN_HARD   = {194.0f, 346.0f, 132.0f, 70.0f};
constexpr Rectangle PORTRAIT_BACK_BTN = {176.0f, 532.0f, 168.0f, 44.0f};

Rectangle DifficultyBtnRect(int idx) {
    if (idx == 0) return DIFF_BTN_EASY;
    if (idx == 1) return DIFF_BTN_MEDIUM;
    return DIFF_BTN_HARD;
}

Rectangle DifficultyHitRect(int idx) {
    Rectangle r = DifficultyBtnRect(idx);
    return {110.0f, r.y, 300.0f, r.height + 26.0f};
}

Vector2 SettingsOrigin(int winW, int winH) {
    return {
        std::floor((winW - static_cast<float>(UI::MENU_WINDOW_WIDTH)) * 0.5f),
        std::floor((winH - static_cast<float>(UI::MENU_WINDOW_HEIGHT)) * 0.5f)
    };
}

// ============================================================================
// SOLO IN-GAME 600 x 680 HUD & MODAL GEOMETRY (3-Column Centered Layout)
// ============================================================================
constexpr Rectangle HUD_HOLD_FRAME  = {14.0f,  30.0f,  112.0f, 126.0f};
constexpr Rectangle HUD_BEST_BOX    = {14.0f,  170.0f, 112.0f, 114.0f};
constexpr Rectangle HUD_INFO_BOX    = {14.0f,  420.0f, 112.0f, 230.0f};
constexpr Rectangle HUD_NEXT_FRAME  = {474.0f, 30.0f,  112.0f, 134.0f};
constexpr Rectangle HUD_PLAYER_BOX  = {474.0f, 178.0f, 112.0f, 84.0f};
constexpr Rectangle HUD_PAUSE_BTN   = {474.0f, 582.0f, 112.0f, 68.0f};

// Pause Modal centered inside 600 x 680
constexpr Rectangle PAUSE_MODAL_RECT   = {116.0f, 144.0f, 368.0f, 392.0f};
constexpr Rectangle PAUSE_BTN_RESUME   = {162.0f, 232.0f, 130.0f, 78.0f};
constexpr Rectangle PAUSE_BTN_RETRY    = {308.0f, 232.0f, 130.0f, 78.0f};
constexpr Rectangle PAUSE_BTN_SETTINGS = {162.0f, 332.0f, 276.0f, 46.0f};
constexpr Rectangle PAUSE_BTN_MENU     = {162.0f, 392.0f, 276.0f, 46.0f};

// Game Over Modal centered inside 600 x 680
constexpr Rectangle OVER_MODAL_RECT = {108.0f, 128.0f, 384.0f, 424.0f};
constexpr Rectangle OVER_BTN_RETRY  = {152.0f, 418.0f, 136.0f, 82.0f};
constexpr Rectangle OVER_BTN_MENU   = {312.0f, 432.0f, 136.0f, 56.0f};

// ============================================================================
// TWO PLAYERS INTRO (520 x 600) & VERSUS MODALS (920 x 680)
// ============================================================================
constexpr Rectangle INTRO_PANEL_P1  = {28.0f,  76.0f,  224.0f, 224.0f};
constexpr Rectangle INTRO_PANEL_P2  = {268.0f, 76.0f,  224.0f, 224.0f};
constexpr Rectangle INTRO_RULES     = {28.0f,  314.0f, 464.0f, 138.0f};
constexpr Rectangle INTRO_BTN_START = {112.0f, 470.0f, 140.0f, 72.0f};
constexpr Rectangle INTRO_BTN_BACK  = {268.0f, 482.0f, 140.0f, 48.0f};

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

    // Drifting miniature pixel tiles tucked in the left/right margins of 520 x 600
    const float xs[8] = {18.0f, 48.0f, 26.0f, 62.0f, 442.0f, 474.0f, 456.0f, 486.0f};
    const float ys[8] = {72.0f, 230.0f, 410.0f, 148.0f, 164.0f, 390.0f, 240.0f, 96.0f};
    for (int i = 0; i < 8; ++i) {
        bgParticles[i] = {
            xs[i],
            ys[i],
            13.0f + (i % 3) * 6.0f,
            1 + (i % 7),
            (i % 2 == 0) ? 15.0f : 18.0f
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

void UIManager::StartCountdown() {
    countdownRemaining = 3.5f;
}

bool UIManager::UpdateCountdown() {
    if (countdownRemaining <= 0.0f) {
        return false;
    }

    countdownRemaining -= GetFrameTime();

    if (countdownRemaining <= 0.0f) {
        countdownRemaining = 0.0f;
        lastDropUpdateTime = GetTime();
    }

    return true;
}

void UIManager::DrawCountdown() const {
    if (countdownRemaining <= 0.0f) {
        return;
    }

    std::string text;

    if (countdownRemaining > 0.5f) {
        int number = static_cast<int>(
            std::ceil(countdownRemaining - 0.5f)
        );

        text = std::to_string(number);
    } else {
        text = "GO!";
    }

    Rectangle bounds = {
        0.0f,
        0.0f,
        static_cast<float>(GetScreenWidth()),
        static_cast<float>(GetScreenHeight())
    };

    DrawRectangleRec(bounds, Fade(BLACK, 0.55f));

    DrawTextCentered(
        text,
        bounds,
        64.0f,
        countdownRemaining > 0.5f
            ? UI::ACCENT_GOLD
            : GREEN
    );
}

const char* UIManager::DifficultyLabel(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy: return "EASY";
        case Difficulty::Normal: return "MEDIUM";
        case Difficulty::Hard: return "HARD";
    }
    return "EASY";
}

const char* UIManager::DifficultyDesc(Difficulty diff, bool vsAi) {
    if (vsAi) {
        switch (diff) {
            case Difficulty::Easy:   return "PLAYFUL & RELAXED BOT";
            case Difficulty::Normal: return "SMART & BALANCED RIVAL";
            case Difficulty::Hard:   return "RELENTLESS MASTER AI";
        }
    } else {
        switch (diff) {
            case Difficulty::Easy:   return "CHILL & RELAXED PACE";
            case Difficulty::Normal: return "CLASSIC ARCADE PACE";
            case Difficulty::Hard:   return "FAST & INTENSE";
        }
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
    StartCountdown();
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
    StartCountdown();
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

    if (UpdateCountdown()) {
        return;
    }

    if (activeLayout == WindowLayout::PortraitMenu) {
        float dt = GetFrameTime();
        for (BgParticle& p : bgParticles) {
            p.y += p.speed * dt;
            if (p.y > static_cast<float>(UI::MENU_WINDOW_HEIGHT - 18)) {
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
        introFocus = 0;
        game.OpenMenu();
        state = ScreenState::TwoPlayersIntro;
        return;
    } else if (triggered == 0 || triggered == 2) {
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
        if (CheckCollisionPointRec(mouse, DifficultyHitRect(i))) {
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
        StartCountdown();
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
        StartCountdown();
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
    Vector2 orig = SettingsOrigin(GetScreenWidth(), GetScreenHeight());
    Rectangle backBtn  = {orig.x + 176.0f, orig.y + 532.0f, 168.0f, 44.0f};
    Rectangle tabAudio = {orig.x + 40.0f,  orig.y + 68.0f,  212.0f, 36.0f};
    Rectangle tabKeys  = {orig.x + 268.0f, orig.y + 68.0f,  212.0f, 36.0f};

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
            Rectangle rowRect = {orig.x + 58.0f, orig.y + 130.0f + r * 62.0f, 404.0f, 50.0f};
            if (CheckCollisionPointRec(mouse, rowRect)) settingsRow = r;
        }

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            Rectangle bgmBar = {orig.x + 266.0f, orig.y + 130.0f + 1 * 62.0f + 12.0f, 178.0f, 26.0f};
            if (CheckCollisionPointRec(mouse, bgmBar)) {
                float ratio = std::clamp((mouse.x - bgmBar.x) / bgmBar.width, 0.0f, 1.0f);
                s.musicVolume = std::round(ratio * 10.0f) / 10.0f;
                if (s.musicVolume > 0.0f) s.music = true;
                changed = true;
            }
            Rectangle sfxBar = {orig.x + 266.0f, orig.y + 130.0f + 3 * 62.0f + 12.0f, 178.0f, 26.0f};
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
                Rectangle rowRect = {orig.x + 58.0f, orig.y + 130.0f + r * 62.0f, 404.0f, 50.0f};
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
            Rectangle r = {orig.x + 58.0f, orig.y + 128.0f + i * 39.0f, 404.0f, 33.0f};
            if (clicked && CheckCollisionPointRec(mouse, r)) {
                capturingKeyIndex = i;
                settingsNotice = "PRESS NEW KEY...";
                game.Click();
                return;
            }
        }
        Rectangle resetBtn = {orig.x + 140.0f, orig.y + 448.0f, 240.0f, 34.0f};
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
        Rectangle tab = {28.0f + i * 118.0f, 68.0f, 110.0f, 34.0f};
        if (clicked && CheckCollisionPointRec(mouse, tab)) {
            scoreFilter = i - 1;
            game.Click();
        }
    }
}

// ============================================================================
// SHARED UI DRAWING HELPERS & DECORATIVE BACKDROPS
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

void UIManager::DrawKeyCap(Rectangle bounds, const std::string& label, Color borderColor) const {
    Rectangle r = {std::floor(bounds.x), std::floor(bounds.y), std::floor(bounds.width), std::floor(bounds.height)};
    DrawRectangleRec({r.x, r.y + 2.0f, r.width, r.height}, {8, 10, 18, 220});
    DrawRectangleRec(r, UI::BG_DEEP);
    DrawRectangleLinesEx(r, 1.0f, borderColor);
    DrawTextCentered(label, r, UI::FONT_LABEL, UI::ACCENT_GOLD);
}

void UIManager::DrawModalBackButton(Rectangle bounds, bool hovered, bool pressed, const char* label) const {
    Rectangle r = bounds;
    if (pressed) r.y += 2.0f;
    assets.DrawModalPanel(r);
    if (hovered) {
        DrawRectangleLinesEx(r, 1.0f, UI::ACCENT_GOLD);
    }
    assets.DrawSprite(SpriteId::IconBack, {r.x + 14.0f, r.y + (r.height - 22.0f) * 0.5f, 17.0f, 22.0f});
    DrawTextCentered(label, {r.x + 32.0f, r.y, r.width - 42.0f, r.height},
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

void UIManager::DrawStarfield(int width, int height, bool drawCabinetFrame, bool drawMarginTiles) const {
    ClearBackground(UI::BG_DEEP);

    float t = static_cast<float>(GetTime());
    int starCount = (width > 700) ? 56 : 42;
    for (int i = 0; i < starCount; ++i) {
        int sx = (i * 113 + 29) % std::max(1, width - 32) + 16;
        int sy = (i * 157 + 19) % std::max(1, height - 32) + 16;
        float pulse = 0.35f + 0.65f * (0.5f + 0.5f * std::sin(t * 2.2f + static_cast<float>(i) * 1.3f));
        if (i % 8 == 0) {
            // Cute 5-pixel twinkling cross-sparkle
            Color glow = (i % 16 == 0) ? Fade(UI::ACCENT_GOLD, pulse * 0.72f)
                                       : Fade(UI::ACCENT_CYAN, pulse * 0.68f);
            DrawRectangle(sx, sy, 2, 2, glow);
            if (pulse > 0.62f) {
                DrawRectangle(sx - 2, sy, 2, 2, Fade(glow, 0.55f));
                DrawRectangle(sx + 2, sy, 2, 2, Fade(glow, 0.55f));
                DrawRectangle(sx, sy - 2, 2, 2, Fade(glow, 0.55f));
                DrawRectangle(sx, sy + 2, 2, 2, Fade(glow, 0.55f));
            }
        } else {
            Color sc = (i % 4 == 0) ? Fade(UI::ACCENT_CYAN, pulse * 0.55f)
                                    : Fade(UI::CREAM_TITLE, pulse * 0.38f);
            DrawRectangle(sx, sy, 2, 2, sc);
        }
    }

    if (drawMarginTiles) {
        for (const BgParticle& p : bgParticles) {
            assets.DrawBlockTile(p.tileId, p.x, p.y, p.size, Fade(WHITE, 0.22f));
        }
    }

    if (drawCabinetFrame) {
        // Subtle retro arcade cabinet border with golden pixel corner accents
        Rectangle outer = {8.0f, 8.0f, static_cast<float>(width - 16), static_cast<float>(height - 16)};
        DrawRectangleLinesEx(outer, 1.0f, UI::BG_GRID_LINE);

        const float cl = 10.0f;
        const Color cc = Fade(UI::ACCENT_GOLD, 0.65f);
        DrawRectangleRec({outer.x, outer.y, cl, 2.0f}, cc);
        DrawRectangleRec({outer.x, outer.y, 2.0f, cl}, cc);
        DrawRectangleRec({outer.x + outer.width - cl, outer.y, cl, 2.0f}, cc);
        DrawRectangleRec({outer.x + outer.width - 2.0f, outer.y, 2.0f, cl}, cc);
        DrawRectangleRec({outer.x, outer.y + outer.height - 2.0f, cl, 2.0f}, cc);
        DrawRectangleRec({outer.x, outer.y + outer.height - cl, 2.0f, cl}, cc);
        DrawRectangleRec({outer.x + outer.width - cl, outer.y + outer.height - 2.0f, cl, 2.0f}, cc);
        DrawRectangleRec({outer.x + outer.width - 2.0f, outer.y + outer.height - cl, 2.0f, cl}, cc);
    }
}

void UIManager::DrawHeroLogo(float titleY) const {
    float t = static_cast<float>(GetTime());
    const char* letters[6] = {"T", "E", "T", "R", "I", "S"};
    const Color letterCols[6] = {
        UI::ACCENT_CYAN, UI::ACCENT_GOLD, UI::ACCENT_PURPLE,
        UI::ACCENT_GREEN, UI::ACCENT_RED, UI::ACCENT_ORANGE
    };
    float heroSize = 36.0f;
    float stepX = 44.0f;
    float totalW = 5.0f * stepX + 36.0f;
    float startX = (UI::MENU_WINDOW_WIDTH - totalW) * 0.5f;
    for (int i = 0; i < 6; ++i) {
        float lx = std::floor(startX + i * stepX);
        float ly = std::floor(titleY + std::sin(t * 2.8f + i * 0.55f) * 2.0f);
        DrawTextEx(assets.GetFont(), letters[i], {lx + 3.0f, ly + 4.0f}, heroSize, 1.0f, {8, 10, 18, 255});
        DrawTextEx(assets.GetFont(), letters[i], {lx, ly}, heroSize, 1.0f, letterCols[i]);
    }

    float bannerW = 220.0f;
    float bannerH = 22.0f;
    float bannerX = (UI::MENU_WINDOW_WIDTH - bannerW) * 0.5f;
    float bannerY = titleY + 46.0f;
    assets.DrawSprite(SpriteId::IconStarGold, {bannerX - 26.0f, bannerY + 2.0f, 18.0f, 18.0f});
    assets.DrawSprite(SpriteId::TitleTetrisRetro, {bannerX, bannerY, bannerW, bannerH});
    assets.DrawSprite(SpriteId::IconStarGold, {bannerX + bannerW + 8.0f, bannerY + 2.0f, 18.0f, 18.0f});
}

void UIManager::DrawSubscreenHeader(SpriteId icon, const std::string& title, float y) const {
    const Font& font = assets.GetFont();
    float fontSize = UI::FONT_HEADING;
    Vector2 m = MeasureTextEx(font, title.c_str(), fontSize, UI::FONT_SPACING);
    float iconW = 24.0f;
    float iconH = 26.0f;
    float gap = 10.0f;
    float groupW = iconW + gap + m.x;
    float gx = std::floor((UI::MENU_WINDOW_WIDTH - groupW) * 0.5f);

    assets.DrawSprite(icon, {gx, y - 2.0f, iconW, iconH});
    DrawTextEx(font, title.c_str(), {gx + iconW + gap + 2.0f, y + 6.0f}, fontSize, UI::FONT_SPACING, {8, 10, 18, 255});
    DrawTextEx(font, title.c_str(), {gx + iconW + gap, y + 4.0f}, fontSize, UI::FONT_SPACING, UI::CREAM_TITLE);

    // Decorative pixel divider underneath title
    float divY = y + 32.0f;
    float cx = UI::MENU_WINDOW_WIDTH * 0.5f;
    DrawRectangleRec({cx - 136.0f, divY, 120.0f, 2.0f}, UI::BG_GRID_LINE);
    DrawRectangleRec({cx - 3.0f, divY - 2.0f, 6.0f, 6.0f}, UI::ACCENT_GOLD);
    DrawRectangleRec({cx + 16.0f, divY, 120.0f, 2.0f}, UI::BG_GRID_LINE);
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
                DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
            }
            DrawSettingsScreen();
            break;
        case ScreenState::Guide:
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
            DrawHighScoresScreen();
            break;
    }

    DrawCountdown();
}

void UIManager::DrawMainMenu() const {
    DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
    DrawHeroLogo(MENU_TITLE_Y);

    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    float t = static_cast<float>(GetTime());

    // 1. Player Profile & Top Scores Chips
    bool hoverProf = CheckCollisionPointRec(mouse, MENU_PROFILE_CHIP) || editingProfile;
    assets.DrawModalPanel(MENU_PROFILE_CHIP);
    if (editingProfile) {
        DrawRectangleLinesEx(MENU_PROFILE_CHIP, 2.0f, UI::ACCENT_GOLD);
    } else if (hoverProf) {
        DrawRectangleLinesEx(MENU_PROFILE_CHIP, 1.0f, UI::ACCENT_CYAN);
    }
    assets.DrawSprite(SpriteId::IconPerson,
                      {MENU_PROFILE_CHIP.x + 12.0f, MENU_PROFILE_CHIP.y + 10.0f, 21.0f, 26.0f});
    std::string tagText = editingProfile
        ? profileDraft + (static_cast<int>(GetTime() * 3.0) % 2 == 0 ? "_" : " ")
        : profileName;
    DrawTextCentered(tagText,
                     {MENU_PROFILE_CHIP.x + 36.0f, MENU_PROFILE_CHIP.y,
                      MENU_PROFILE_CHIP.width - 44.0f, MENU_PROFILE_CHIP.height},
                     UI::FONT_BODY, hoverProf ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    bool hoverScores = CheckCollisionPointRec(mouse, MENU_SCORES_CHIP);
    assets.DrawModalPanel(MENU_SCORES_CHIP);
    if (hoverScores) {
        DrawRectangleLinesEx(MENU_SCORES_CHIP, 1.0f, UI::ACCENT_GOLD);
    }
    assets.DrawSprite(SpriteId::IconStarGold,
                      {MENU_SCORES_CHIP.x + 12.0f, MENU_SCORES_CHIP.y + 11.0f, 24.0f, 24.0f});
    DrawTextCentered("TOP SCORES",
                     {MENU_SCORES_CHIP.x + 38.0f, MENU_SCORES_CHIP.y,
                      MENU_SCORES_CHIP.width - 46.0f, MENU_SCORES_CHIP.height},
                     UI::FONT_BODY, hoverScores ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    // 2. Cute Compact Pixel Tetromino Spacecraft Mascot (preserves main's charm without bloat)
    {
        float bob = std::floor(std::sin(t * 2.5f) * 2.0f);
        float cx = UI::MENU_WINDOW_WIDTH * 0.5f;
        float cy = 198.0f + bob;
        const float ts = 17.0f;

        // Subtle side horizon accents + 2 tiny symmetrical companion gems
        DrawRectangleRec({58.0f, 198.0f, 92.0f, 2.0f}, UI::BG_GRID_LINE);
        DrawRectangleRec({370.0f, 198.0f, 92.0f, 2.0f}, UI::BG_GRID_LINE);
        assets.DrawBlockTile(5, cx - 86.0f, 191.0f - bob * 0.5f, 14.0f, Fade(WHITE, 0.85f));
        assets.DrawBlockTile(3, cx + 72.0f, 191.0f + bob * 0.5f, 14.0f, Fade(WHITE, 0.85f));

        // Miniature Tetromino Ship
        assets.DrawBlockTile(7, cx - ts * 0.5f, cy - ts * 1.5f, ts);  // Nose (Red)
        assets.DrawBlockTile(1, cx - ts * 0.5f, cy - ts * 0.5f, ts);  // Core (Orange)
        assets.DrawBlockTile(6, cx - ts * 1.5f, cy - ts * 0.5f, ts);  // Left Wing (Purple)
        assets.DrawBlockTile(2, cx + ts * 0.5f, cy - ts * 0.5f, ts);  // Right Wing (Blue)
        assets.DrawBlockTile(3, cx - ts * 2.5f, cy + ts * 0.5f, ts);  // Left Fin (Cyan)
        assets.DrawBlockTile(3, cx + ts * 1.5f, cy + ts * 0.5f, ts);  // Right Fin (Cyan)
        assets.DrawBlockTile(4, cx - ts * 0.5f, cy + ts * 0.5f, ts);  // Thruster (Yellow)

        float flameH = 5.0f + std::floor(std::abs(std::sin(t * 14.0f)) * 5.0f);
        DrawRectangleRec({cx - 7.0f, cy + ts * 1.55f, 5.0f, flameH}, UI::ACCENT_GOLD);
        DrawRectangleRec({cx + 2.0f, cy + ts * 1.55f, 5.0f, flameH}, UI::ACCENT_ORANGE);
    }

    // 3. Game Mode Rows
    auto drawModeRow = [&](int idx, SpriteId iconId, SpriteId btnId, Rectangle iconR, Rectangle btnR, Rectangle hitR) {
        bool focused = (menuFocus == idx);
        bool pressed = focused && ((mouseDown && CheckCollisionPointRec(mouse, hitR)) || IsKeyDown(KEY_ENTER));
        Rectangle ir = iconR;
        if (pressed) ir.y += 2.0f;
        else if (focused) ir.y -= 1.0f;

        if (focused) {
            float arrowShift = std::floor(std::sin(t * 6.0f) * 2.0f);
            assets.DrawSprite(SpriteId::IconArrowRight,
                              {iconR.x - 24.0f + arrowShift, iconR.y + (iconR.height - 18.0f) * 0.5f, 16.0f, 18.0f});
        }
        assets.DrawSprite(iconId, ir);
        if (focused) {
            BeginBlendMode(BLEND_ADDITIVE);
            assets.DrawSprite(iconId, ir, {50, 50, 40, 255});
            EndBlendMode();
        }
        assets.DrawSpriteButton(btnId, btnR, focused, pressed);
    };
    drawModeRow(0, SpriteId::ModeIcon1P, SpriteId::BtnSinglePlayer, MENU_ICON_1P, MENU_BTN_1P, MENU_HIT_1P);
    drawModeRow(1, SpriteId::ModeIcon2P, SpriteId::BtnTwoPlayers,   MENU_ICON_2P, MENU_BTN_2P, MENU_HIT_2P);
    drawModeRow(2, SpriteId::ModeIconAI, SpriteId::BtnPlayVsAI,     MENU_ICON_AI, MENU_BTN_AI, MENU_HIT_AI);

    // 4. Settings & Guide Row
    bool setPressed = (menuFocus == 3) && ((mouseDown && CheckCollisionPointRec(mouse, MENU_BTN_SETTINGS)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnSettings, MENU_BTN_SETTINGS, menuFocus == 3, setPressed);
    bool guidePressed = (menuFocus == 4) && ((mouseDown && CheckCollisionPointRec(mouse, MENU_BTN_GUIDE)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnGuide, MENU_BTN_GUIDE, menuFocus == 4, guidePressed);

    // 5. Cute 7-Tile Tetromino Footer Parade
    DrawRectangleRec({122.0f, 518.0f, 276.0f, 2.0f}, UI::BG_GRID_LINE);
    const float tileSz = 18.0f;
    const float tileGap = 8.0f;
    float rowW = 7.0f * tileSz + 6.0f * tileGap;
    float startTileX = (UI::MENU_WINDOW_WIDTH - rowW) * 0.5f;
    for (int i = 0; i < 7; ++i) {
        float waveY = std::floor(std::sin(t * 3.0f + i * 0.7f) * 1.5f);
        assets.DrawBlockTile(i + 1, startTileX + i * (tileSz + tileGap), 536.0f + waveY, tileSz);
    }
}

void UIManager::DrawSoloDifficulty() const {
    DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    bool vsAi = (pendingMode == ScreenState::PlayVsAI);

    DrawSubscreenHeader(vsAi ? SpriteId::ModeIconAI : SpriteId::ModeIcon1P,
                        vsAi ? "PLAY VS AI" : "SELECT DIFFICULTY", 24.0f);

    DrawTextCentered(vsAi ? "CHOOSE YOUR CPU OPPONENT" : "PICK YOUR COMFORT PACE",
                     {40.0f, 70.0f, 440.0f, 18.0f}, UI::FONT_LABEL,
                     vsAi ? UI::ACCENT_CYAN : UI::TEXT_MUTED);

    const SpriteId btnIds[3] = {SpriteId::BtnEasy, SpriteId::BtnMedium, SpriteId::BtnHard};
    const Difficulty diffs[3] = {Difficulty::Easy, Difficulty::Normal, Difficulty::Hard};
    float t = static_cast<float>(GetTime());

    for (int i = 0; i < 3; ++i) {
        Rectangle r = DifficultyBtnRect(i);
        bool focused = (diffFocus == i);
        bool pressed = focused && ((mouseDown && CheckCollisionPointRec(mouse, DifficultyHitRect(i))) || IsKeyDown(KEY_ENTER));

        if (focused) {
            float pulse = std::floor(std::sin(t * 5.0f) * 2.0f);
            assets.DrawSprite(SpriteId::IconStarGold, {r.x - 30.0f - pulse, r.y + (r.height - 20.0f) * 0.5f, 20.0f, 20.0f});
            assets.DrawSprite(SpriteId::IconStarGold, {r.x + r.width + 10.0f + pulse, r.y + (r.height - 20.0f) * 0.5f, 20.0f, 20.0f});
        }

        assets.DrawSpriteButton(btnIds[i], r, focused, pressed);

        // Clean descriptive caption below each difficulty button (no raw sec/step numbers)
        DrawTextCentered(DifficultyDesc(diffs[i], vsAi),
                         {40.0f, r.y + r.height + 10.0f, 440.0f, 16.0f},
                         UI::FONT_LABEL, focused ? DifficultyColor(diffs[i]) : UI::TEXT_MUTED);
    }

    DrawRectangleRec({120.0f, 488.0f, 280.0f, 2.0f}, UI::BG_GRID_LINE);

    bool backFocused = (diffFocus == 3);
    bool backPressed = backFocused && ((mouseDown && CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(PORTRAIT_BACK_BTN, backFocused, backPressed, "BACK");
}

void UIManager::DrawSoloGameplay() const {
    DrawStarfield(UI::GAME_WINDOW_WIDTH, UI::GAME_WINDOW_HEIGHT, false, false);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    Vector2 shake = (game.settings.shake && state == ScreenState::Playing)
        ? game.GetShakeOffset()
        : Vector2{0.0f, 0.0f};
    Camera2D cam = {shake, {0.0f, 0.0f}, 0.0f, 1.0f};
    BeginMode2D(cam);

    // 1. Center Playfield (20x10 centered horizontally at x = 150..450)
    game.Draw(&assets);

    // 2. Left Column: HOLD, BEST & MODE, SCORE / LINES / LEVEL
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

    // Best Score & Difficulty Card
    assets.DrawModalPanel(HUD_BEST_BOX);
    assets.DrawSprite(SpriteId::IconStarGold, {HUD_BEST_BOX.x + 16.0f, HUD_BEST_BOX.y + 13.0f, 16.0f, 16.0f});
    DrawTextLeft("BEST", HUD_BEST_BOX.x + 38.0f, HUD_BEST_BOX.y + 17.0f, UI::FONT_LABEL, UI::ACCENT_GOLD);
    int liveBest = std::max(preGameBestScore, game.score);
    DrawTextCentered(std::to_string(liveBest),
                     {HUD_BEST_BOX.x + 6.0f, HUD_BEST_BOX.y + 38.0f, HUD_BEST_BOX.width - 12.0f, 22.0f},
                     UI::FONT_TEXT, UI::CREAM_TITLE);
    DrawRectangleRec({HUD_BEST_BOX.x + 14.0f, HUD_BEST_BOX.y + 68.0f, HUD_BEST_BOX.width - 28.0f, 2.0f}, UI::BG_GRID_LINE);
    Difficulty diff = game.GetDifficulty();
    DrawTextCentered(DifficultyLabel(diff),
                     {HUD_BEST_BOX.x + 8.0f, HUD_BEST_BOX.y + 76.0f, HUD_BEST_BOX.width - 16.0f, 22.0f},
                     UI::FONT_LABEL, DifficultyColor(diff));

    // Score / Lines / Level Box with crisp dividers
    assets.DrawModalPanel(HUD_INFO_BOX);
    const char* statNames[3] = {"SCORE", "LINES", "LEVEL"};
    const std::string statValues[3] = {
        std::to_string(game.score), std::to_string(game.GetLinesCleared()), std::to_string(game.GetLevel())
    };
    const Color statColors[3] = {UI::CREAM_TITLE, UI::TEXT_PRIMARY, UI::ACCENT_GOLD};
    for (int i = 0; i < 3; ++i) {
        float y = HUD_INFO_BOX.y + 20.0f + i * 68.0f;
        DrawTextCentered(statNames[i], {HUD_INFO_BOX.x + 6.0f, y, HUD_INFO_BOX.width - 12.0f, 14.0f},
                         UI::FONT_LABEL, UI::TEXT_MUTED);
        DrawTextCentered(statValues[i], {HUD_INFO_BOX.x + 6.0f, y + 20.0f, HUD_INFO_BOX.width - 12.0f, 22.0f},
                         UI::FONT_STAT, statColors[i]);
        if (i < 2) {
            DrawRectangleRec({HUD_INFO_BOX.x + 14.0f, y + 52.0f, HUD_INFO_BOX.width - 28.0f, 2.0f}, UI::BG_GRID_LINE);
        }
    }

    // 3. Right Column: NEXT, PLAYER TAG & PAUSE
    assets.DrawSprite(SpriteId::FrameNext, HUD_NEXT_FRAME);
    Rectangle nextWell = {
        HUD_NEXT_FRAME.x + 14.0f,
        HUD_NEXT_FRAME.y + 36.0f,
        HUD_NEXT_FRAME.width - 28.0f,
        HUD_NEXT_FRAME.height - 48.0f
    };
    game.GetNextBlock().DrawCentered(nextWell, &assets, 18.0f);

    assets.DrawModalPanel(HUD_PLAYER_BOX);
    assets.DrawSprite(SpriteId::IconPerson,
                      {HUD_PLAYER_BOX.x + (HUD_PLAYER_BOX.width - 22.0f) * 0.5f, HUD_PLAYER_BOX.y + 14.0f, 22.0f, 26.0f});
    DrawTextCentered(profileName,
                     {HUD_PLAYER_BOX.x + 6.0f, HUD_PLAYER_BOX.y + 48.0f, HUD_PLAYER_BOX.width - 12.0f, 20.0f},
                     UI::FONT_LABEL, UI::ACCENT_CYAN);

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
    DrawRectangleRec({PAUSE_MODAL_RECT.x + 36.0f, PAUSE_MODAL_RECT.y + 74.0f, PAUSE_MODAL_RECT.width - 72.0f, 2.0f},
                     UI::BG_GRID_LINE);

    DrawTextCentered("SCORE " + std::to_string(game.score) + "  |  LV " + std::to_string(game.GetLevel()),
                     {PAUSE_MODAL_RECT.x + 20.0f, PAUSE_MODAL_RECT.y + 84.0f, PAUSE_MODAL_RECT.width - 40.0f, 18.0f},
                     UI::FONT_LABEL, UI::TEXT_MUTED);

    bool pressResume = (pauseFocus == 0) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_RESUME)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnStart, PAUSE_BTN_RESUME, pauseFocus == 0, pressResume);

    bool pressRetry = (pauseFocus == 1) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_RETRY)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnRetry, PAUSE_BTN_RETRY, pauseFocus == 1, pressRetry);

    bool pressSet = (pauseFocus == 2) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_SETTINGS)) || IsKeyDown(KEY_ENTER));
    Rectangle setRect = PAUSE_BTN_SETTINGS;
    if (pressSet) setRect.y += 2.0f;
    assets.DrawModalPanel(setRect);
    if (pauseFocus == 2) {
        DrawRectangleLinesEx(setRect, 1.0f, UI::ACCENT_GOLD);
    }
    assets.DrawSprite(SpriteId::IconGear, {setRect.x + 18.0f, setRect.y + 11.0f, 24.0f, 24.0f});
    DrawTextCentered("SETTINGS",
                     {setRect.x + 44.0f, setRect.y, setRect.width - 54.0f, setRect.height},
                     UI::FONT_BODY, pauseFocus == 2 ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

    bool pressMenu = (pauseFocus == 3) && ((mouseDown && CheckCollisionPointRec(mouse, PAUSE_BTN_MENU)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(PAUSE_BTN_MENU, pauseFocus == 3, pressMenu, "MAIN MENU");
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
        assets.DrawSprite(SpriteId::IconStarGold, {OVER_MODAL_RECT.x + 68.0f, OVER_MODAL_RECT.y + 128.0f, 18.0f, 18.0f});
        DrawTextCentered("NEW HIGH SCORE!",
                         {OVER_MODAL_RECT.x + 90.0f, OVER_MODAL_RECT.y + 128.0f, OVER_MODAL_RECT.width - 180.0f, 20.0f},
                         UI::FONT_LABEL, UI::ACCENT_GOLD);
        assets.DrawSprite(SpriteId::IconStarGold, {OVER_MODAL_RECT.x + OVER_MODAL_RECT.width - 86.0f, OVER_MODAL_RECT.y + 128.0f, 18.0f, 18.0f});
    }

    DrawTextCentered("FINAL SCORE",
                     {OVER_MODAL_RECT.x, OVER_MODAL_RECT.y + 160.0f, OVER_MODAL_RECT.width, 18.0f},
                     UI::FONT_LABEL, UI::TEXT_MUTED);
    DrawTextCentered(std::to_string(game.score),
                     {OVER_MODAL_RECT.x, OVER_MODAL_RECT.y + 184.0f, OVER_MODAL_RECT.width, 34.0f},
                     UI::FONT_TITLE, UI::CREAM_TITLE);

    DrawRectangleRec({OVER_MODAL_RECT.x + 44.0f, OVER_MODAL_RECT.y + 228.0f, OVER_MODAL_RECT.width - 88.0f, 2.0f},
                     UI::BG_GRID_LINE);

    int best = std::max(scores.BestFor(profileName), game.score);
    DrawTextCentered("BEST " + std::to_string(best) + "   |   LINES " + std::to_string(game.GetLinesCleared()),
                     {OVER_MODAL_RECT.x + 16.0f, OVER_MODAL_RECT.y + 240.0f, OVER_MODAL_RECT.width - 32.0f, 22.0f},
                     UI::FONT_LABEL, UI::ACCENT_GOLD);

    bool pressRetry = (gameOverFocus == 0) && ((mouseDown && CheckCollisionPointRec(mouse, OVER_BTN_RETRY)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnRetry, OVER_BTN_RETRY, gameOverFocus == 0, pressRetry);

    bool pressMenu = (gameOverFocus == 1) && ((mouseDown && CheckCollisionPointRec(mouse, OVER_BTN_MENU)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(OVER_BTN_MENU, gameOverFocus == 1, pressMenu, "MENU");
}

void UIManager::DrawSettingsScreen() const {
    Vector2 orig = SettingsOrigin(GetScreenWidth(), GetScreenHeight());
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    assets.DrawSprite(SpriteId::IconGear, {orig.x + 166.0f, orig.y + 22.0f, 26.0f, 26.0f});
    DrawTextLeft("SETTINGS", orig.x + 204.0f, orig.y + 27.0f, UI::FONT_HEADING, UI::CREAM_TITLE);

    Rectangle tabAudio = {orig.x + 40.0f,  orig.y + 68.0f, 212.0f, 36.0f};
    Rectangle tabKeys  = {orig.x + 268.0f, orig.y + 68.0f, 212.0f, 36.0f};
    assets.DrawModalPanel(tabAudio);
    if (settingsTab == 0) DrawRectangleLinesEx(tabAudio, 2.0f, UI::ACCENT_GOLD);
    DrawTextCentered("AUDIO & FX", tabAudio, UI::FONT_TEXT,
                     settingsTab == 0 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    assets.DrawModalPanel(tabKeys);
    if (settingsTab == 1) DrawRectangleLinesEx(tabKeys, 2.0f, UI::ACCENT_GOLD);
    DrawTextCentered("CONTROLS", tabKeys, UI::FONT_TEXT,
                     settingsTab == 1 ? UI::ACCENT_GOLD : UI::TEXT_MUTED);

    Rectangle mainBox = {orig.x + 40.0f, orig.y + 114.0f, 440.0f, 404.0f};
    assets.DrawModalPanel(mainBox);

    const Settings& s = game.settings;
    if (settingsTab == 0) {
        const char* names[6] = {"MUSIC", "MUSIC VOL", "SFX", "SFX VOL", "TRACK", "SHAKE"};
        for (int r = 0; r < 6; ++r) {
            Rectangle row = {orig.x + 58.0f, orig.y + 130.0f + r * 62.0f, 404.0f, 50.0f};
            bool active = (settingsRow == r);
            DrawRectangleLinesEx(row, 1.0f, active ? UI::ACCENT_GOLD : UI::BG_GRID_LINE);
            DrawTextLeft(names[r], row.x + 16.0f, row.y + 19.0f, UI::FONT_TEXT,
                         active ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

            auto drawToggleBadge = [&](bool on) {
                Rectangle pill = {row.x + 292.0f, row.y + 11.0f, 92.0f, 28.0f};
                DrawRectangleRec(pill, UI::BG_DEEP);
                DrawRectangleLinesEx(pill, 1.0f, on ? UI::ACCENT_GREEN : UI::SLATE_DARK);
                DrawTextCentered(on ? "ON" : "OFF", pill, UI::FONT_BODY,
                                 on ? UI::ACCENT_GREEN : UI::ACCENT_RED);
            };

            if (r == 0) {
                drawToggleBadge(s.music);
            } else if (r == 1) {
                DrawVolumeBar({orig.x + 266.0f, row.y + 12.0f, 178.0f, 26.0f}, s.musicVolume, s.music, active);
            } else if (r == 2) {
                drawToggleBadge(s.effects);
            } else if (r == 3) {
                DrawVolumeBar({orig.x + 266.0f, row.y + 12.0f, 178.0f, 26.0f}, s.sfxVolume, s.effects, active);
            } else if (r == 4) {
                Rectangle trackBox = {row.x + 208.0f, row.y + 11.0f, 176.0f, 28.0f};
                DrawRectangleRec(trackBox, UI::BG_DEEP);
                DrawRectangleLinesEx(trackBox, 1.0f, UI::ACCENT_CYAN);
                DrawTextCentered(s.track == 0 ? "CRAZY" : "OVERWORLD", trackBox, UI::FONT_LABEL, UI::ACCENT_CYAN);
            } else if (r == 5) {
                drawToggleBadge(s.shake);
            }
        }
    } else {
        for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
            Rectangle row = {orig.x + 58.0f, orig.y + 128.0f + i * 39.0f, 404.0f, 33.0f};
            bool cap = (capturingKeyIndex == i);
            bool hov = CheckCollisionPointRec(mouse, row);
            DrawRectangleLinesEx(row, 1.0f, (cap || hov) ? UI::ACCENT_GOLD : UI::BG_GRID_LINE);
            DrawTextLeft(Settings::ActionName(static_cast<Action>(i)), row.x + 14.0f, row.y + 11.0f,
                         UI::FONT_LABEL, UI::TEXT_PRIMARY);

            Rectangle keyBadge = {row.x + 252.0f, row.y + 4.0f, 138.0f, 25.0f};
            DrawRectangleRec(keyBadge, UI::BG_DEEP);
            DrawRectangleLinesEx(keyBadge, 1.0f, cap ? UI::ACCENT_GREEN : UI::ACCENT_GOLD);
            DrawTextCentered(cap ? "PRESS KEY" : Settings::KeyName(s.keys[i]),
                             keyBadge, UI::FONT_LABEL, cap ? UI::ACCENT_GREEN : UI::ACCENT_GOLD);
        }

        Rectangle resetBtn = {orig.x + 140.0f, orig.y + 448.0f, 240.0f, 34.0f};
        bool hovReset = CheckCollisionPointRec(mouse, resetBtn);
        assets.DrawModalPanel(resetBtn);
        if (hovReset) DrawRectangleLinesEx(resetBtn, 1.0f, UI::ACCENT_GOLD);
        DrawTextCentered("RESET KEYS", resetBtn, UI::FONT_LABEL,
                         hovReset ? UI::ACCENT_GOLD : UI::CREAM_TITLE);

        if (!settingsNotice.empty()) {
            DrawTextCentered(settingsNotice, {orig.x + 40.0f, orig.y + 490.0f, 440.0f, 18.0f},
                             UI::FONT_LABEL, UI::ACCENT_CYAN);
        }
    }

    Rectangle backBtn = {orig.x + 176.0f, orig.y + 532.0f, 168.0f, 44.0f};
    bool hoverBack = CheckCollisionPointRec(mouse, backBtn);
    DrawModalBackButton(backBtn, hoverBack, hoverBack && mouseDown, "BACK");
}

void UIManager::DrawGuideScreen() const {
    DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    const Settings& keys = game.settings;
    auto key = [&](Action a) { return Settings::KeyName(keys.keys[static_cast<int>(a)]); };

    DrawSubscreenHeader(SpriteId::IconQuestion, "HOW TO PLAY", 20.0f);

    // 1. Controls Panel with styled KeyCap badges
    Rectangle ctrlPanel = {28.0f, 66.0f, 464.0f, 212.0f};
    assets.DrawModalPanel(ctrlPanel);
    DrawTextCentered("CONTROLS", {ctrlPanel.x, ctrlPanel.y + 12.0f, ctrlPanel.width, 18.0f},
                     UI::FONT_TEXT, UI::ACCENT_CYAN);
    DrawRectangleRec({ctrlPanel.x + 20.0f, ctrlPanel.y + 34.0f, ctrlPanel.width - 40.0f, 2.0f}, UI::BG_GRID_LINE);

    const std::string keyText[6] = {
        key(Action::Left) + " / " + key(Action::Right),
        key(Action::Rotate) + " / " + key(Action::RotateLeft),
        key(Action::Down),
        key(Action::Drop),
        key(Action::Hold),
        key(Action::Pause) + " / ESC"
    };
    const char* acts[6] = {"MOVE", "ROTATE", "SOFT DROP", "HARD DROP", "HOLD", "PAUSE"};
    for (int i = 0; i < 6; ++i) {
        float ry = ctrlPanel.y + 43.0f + i * 27.0f;
        DrawTextLeft(acts[i], ctrlPanel.x + 30.0f, ry + 6.0f, UI::FONT_LABEL, UI::TEXT_PRIMARY);
        DrawKeyCap({ctrlPanel.x + 244.0f, ry, 190.0f, 22.0f}, keyText[i], UI::SLATE_DARK);
    }

    // 2. Pieces, Ghost & Scoring Showcase Panel
    Rectangle scorePanel = {28.0f, 290.0f, 464.0f, 228.0f};
    assets.DrawModalPanel(scorePanel);
    DrawTextCentered("PIECES & SCORING", {scorePanel.x, scorePanel.y + 12.0f, scorePanel.width, 18.0f},
                     UI::FONT_TEXT, UI::ACCENT_GOLD);
    DrawRectangleRec({scorePanel.x + 20.0f, scorePanel.y + 34.0f, scorePanel.width - 40.0f, 2.0f}, UI::BG_GRID_LINE);

    // Colorful 7 SINGLE TILES + GHOST tile showcase
    float tileSz = 26.0f;
    float tileStep = 36.0f;
    float startTilesX = scorePanel.x + (scorePanel.width - (7.0f * tileStep + tileSz)) * 0.5f;
    for (int i = 1; i <= 7; ++i) {
        assets.DrawBlockTile(i, startTilesX + (i - 1) * tileStep, scorePanel.y + 44.0f, tileSz);
    }
    assets.DrawGhostTile(3, startTilesX + 7.0f * tileStep, scorePanel.y + 44.0f, tileSz);

    struct Row { const char* label; const char* points; Color color; };
    const Row rows[8] = {
        {"1 LINE",  "+100",  UI::TEXT_PRIMARY},  {"2 LINES", "+300",  UI::TEXT_PRIMARY},
        {"3 LINES", "+500",  UI::TEXT_PRIMARY},  {"TETRIS",  "+800",  UI::ACCENT_GOLD},
        {"T-SPIN",  "+400+", UI::ACCENT_PURPLE}, {"B2B",     "+50%",  UI::ACCENT_CYAN},
        {"COMBO",   "+50X",  UI::ACCENT_GREEN},  {"DROP",    "+1/+2", UI::TEXT_MUTED}
    };
    for (int i = 0; i < 8; ++i) {
        float cx = scorePanel.x + (i % 2 == 0 ? 30.0f : 252.0f);
        float ry = scorePanel.y + 84.0f + (i / 2) * 27.0f;
        DrawTextLeft(rows[i].label, cx, ry, UI::FONT_LABEL, rows[i].color);
        DrawTextLeft(rows[i].points, cx + 112.0f, ry, UI::FONT_LABEL, rows[i].color);
    }
    DrawTextCentered("LEVEL UP EVERY 5 LINES",
                     {scorePanel.x, scorePanel.y + 196.0f, scorePanel.width, 18.0f},
                     UI::FONT_SMALL, UI::ACCENT_CYAN);

    bool hoverBack = CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN);
    DrawModalBackButton(PORTRAIT_BACK_BTN, hoverBack, hoverBack && mouseDown, "BACK");
}

void UIManager::DrawHighScoresScreen() const {
    DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    DrawSubscreenHeader(SpriteId::IconStarGold, "TOP SCORES", 20.0f);

    const char* filters[4] = {"ALL", "EASY", "MED", "HARD"};
    for (int i = 0; i < 4; ++i) {
        Rectangle tab = {28.0f + i * 118.0f, 68.0f, 110.0f, 34.0f};
        bool active = (scoreFilter == i - 1);
        assets.DrawModalPanel(tab);
        if (active) {
            DrawRectangleLinesEx(tab, 2.0f, UI::ACCENT_GOLD);
        }
        DrawTextCentered(filters[i], tab, UI::FONT_LABEL, active ? UI::ACCENT_GOLD : UI::TEXT_MUTED);
    }

    Rectangle board = {28.0f, 112.0f, 464.0f, 406.0f};
    assets.DrawModalPanel(board);

    const float colRank = board.x + 20.0f;
    const float colName = board.x + 56.0f;
    const float colScore = board.x + 208.0f;
    const float colMode = board.x + 308.0f;
    const float colLines = board.x + 394.0f;

    DrawTextLeft("#",     colRank,  board.y + 18.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("NAME",  colName,  board.y + 18.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("SCORE", colScore, board.y + 18.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("MODE",  colMode,  board.y + 18.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawTextLeft("LINES", colLines, board.y + 18.0f, UI::FONT_SMALL, UI::ACCENT_CYAN);
    DrawRectangleRec({board.x + 16.0f, board.y + 38.0f, board.width - 32.0f, 2.0f}, UI::BG_GRID_LINE);

    const auto list = scores.Top(scoreFilter);
    if (list.empty()) {
        assets.DrawSprite(SpriteId::IconStarOrange,
                          {board.x + (board.width - 32.0f) * 0.5f, board.y + 156.0f, 32.0f, 32.0f});
        DrawTextCentered("NO SCORES YET", {board.x, board.y + 202.0f, board.width, 22.0f},
                         UI::FONT_TEXT, UI::CREAM_TITLE);
        DrawTextCentered("PLAY SOLO TO CLAIM #1!", {board.x, board.y + 232.0f, board.width, 18.0f},
                         UI::FONT_LABEL, UI::TEXT_MUTED);
    } else {
        for (std::size_t i = 0; i < list.size() && i < 10; ++i) {
            float ry = board.y + 50.0f + static_cast<float>(i) * 34.0f;
            if (i == 0) {
                DrawRectangleRec({board.x + 14.0f, ry - 5.0f, board.width - 28.0f, 26.0f},
                                 Fade(UI::ACCENT_GOLD, 0.10f));
            }
            Color rankCol = (i == 0) ? UI::ACCENT_GOLD
                          : (i == 1) ? UI::ACCENT_CYAN
                          : (i == 2) ? UI::ACCENT_ORANGE
                                     : UI::TEXT_PRIMARY;
            Difficulty entryDiff = static_cast<Difficulty>(list[i].difficulty);
            DrawTextLeft(std::to_string(i + 1), colRank, ry, UI::FONT_LABEL, rankCol);
            DrawTextLeft(list[i].name, colName, ry, UI::FONT_LABEL, rankCol);
            DrawTextLeft(std::to_string(list[i].score), colScore, ry, UI::FONT_LABEL, rankCol);
            DrawTextLeft(DifficultyLabel(entryDiff), colMode, ry + 1.0f, UI::FONT_SMALL, DifficultyColor(entryDiff));
            DrawTextLeft(std::to_string(list[i].lines), colLines, ry, UI::FONT_LABEL, UI::TEXT_MUTED);
        }
    }

    bool hoverBack = CheckCollisionPointRec(mouse, PORTRAIT_BACK_BTN);
    DrawModalBackButton(PORTRAIT_BACK_BTN, hoverBack, hoverBack && mouseDown, "BACK");
}

// ============================================================================
// VERSUS SCREENS: PLAY VS AI & TWO PLAYERS
// ============================================================================

void UIManager::UpdateVersusMatch(Vector2 mouse, bool clicked) {
    VersusMatch* match = ActiveMatch();
    bool twoPlayers = (state == ScreenState::TwoPlayers);

    bool pauseKey = IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F1) ||
                    (!twoPlayers && IsKeyPressed(game.settings.keys[static_cast<int>(Action::Pause)]));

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

    if (match->IsPaused()) {
        if (pauseKey) {
            match->TogglePause();
            StartCountdown();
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
            StartCountdown();
        } else if (triggered == 1) {
            game.Click();
            StartMatch(state, match->GetDifficulty());
        } else if (triggered == 2) {
            LeaveVersusToMenu();
        }
        return;
    }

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
    if (focused) {
        DrawRectangleLinesEx(r, 1.0f, UI::ACCENT_GOLD);
    }
    DrawTextCentered(label, r, UI::FONT_BODY, focused ? UI::ACCENT_GOLD : UI::CREAM_TITLE);
}

void UIManager::DrawVersusMatch() const {
    DrawStarfield(UI::VERSUS_WINDOW_WIDTH, UI::VERSUS_WINDOW_HEIGHT, false, false);
    VersusMatch* match = ActiveMatch();
    Game& leftBoard = match->LeftGame();
    Game& rightBoard = match->RightGame();
    bool live = !match->IsPaused() && !match->IsOver();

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
    } else {
        int sharedLv = duoMatch->SharedSpeedLevel();
        leftHud.name = "PLAYER 1";
        leftHud.role = "LV " + std::to_string(sharedLv);
        leftHud.roleColor = UI::ACCENT_CYAN;

        rightHud.name = "PLAYER 2";
        rightHud.role = "LV " + std::to_string(sharedLv);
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

    Rectangle holdFrame = {hud.x, 40.0f, w, 126.0f};
    Rectangle nextFrame = hud.showHold ? Rectangle{hud.x, 180.0f, w, 134.0f} : Rectangle{hud.x, 40.0f, w, 134.0f};
    Rectangle info      = hud.showHold ? Rectangle{hud.x, 328.0f, w, 212.0f} : Rectangle{hud.x, 188.0f, w, 260.0f};
    Rectangle tag       = hud.showHold ? Rectangle{hud.x, 554.0f, w, 96.0f}  : Rectangle{hud.x, 462.0f, w, 188.0f};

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

    assets.DrawSprite(SpriteId::FrameNext, nextFrame);
    Rectangle nextWell = {nextFrame.x + 14.0f, nextFrame.y + 36.0f,
                          nextFrame.width - 28.0f, nextFrame.height - 48.0f};
    board.GetNextBlock().DrawCentered(nextWell, &assets, 18.0f);

    assets.DrawModalPanel(info);
    int incoming = board.GetPendingGarbage();
    if (incoming > 0) {
        float warnAlpha = 0.45f + 0.45f * std::sin(static_cast<float>(GetTime()) * 8.0f);
        DrawRectangleLinesEx(info, 1.0f, Fade(UI::ACCENT_RED, warnAlpha));
    }

    const char* names[4] = {"SCORE", "LINES", "SENT", "INCOMING"};
    const std::string values[4] = {
        std::to_string(board.score), std::to_string(board.GetLinesCleared()),
        std::to_string(hud.garbageSent), std::to_string(incoming)
    };
    const Color colors[4] = {
        UI::CREAM_TITLE, UI::TEXT_PRIMARY, UI::ACCENT_GREEN, incoming > 0 ? UI::ACCENT_RED : UI::TEXT_DIM
    };
    float step = (info.height - 20.0f) / 4.0f;
    for (int i = 0; i < 4; ++i) {
        float y = info.y + 12.0f + i * step;
        DrawTextCentered(names[i], {info.x + 6.0f, y, w - 12.0f, 14.0f}, UI::FONT_SMALL, UI::TEXT_MUTED);
        DrawTextCentered(values[i], {info.x + 6.0f, y + 16.0f, w - 12.0f, 22.0f}, UI::FONT_STAT, colors[i]);
        if (i < 3) {
            DrawRectangleRec({info.x + 14.0f, y + step - 4.0f, w - 28.0f, 1.0f}, UI::BG_GRID_LINE);
        }
    }

    assets.DrawModalPanel(tag);
    DrawRectangleLinesEx({tag.x + 6.0f, tag.y + 6.0f, w - 12.0f, 2.0f}, 1.0f, Fade(hud.roleColor, 0.55f));
    bool hasRole = !hud.role.empty();
    float groupH = hasRole ? (hud.thinking ? 96.0f : 74.0f) : 54.0f;
    float groupTop = tag.y + (tag.height - groupH) * 0.5f;
    assets.DrawSprite(hud.icon, {tag.x + (w - 24.0f) * 0.5f, groupTop, 24.0f, 26.0f});
    DrawTextCentered(hud.name, {tag.x + 4.0f, groupTop + 34.0f, w - 8.0f, 18.0f}, UI::FONT_LABEL,
                     hasRole ? UI::CREAM_TITLE : hud.roleColor);
    if (hasRole) {
        DrawTextCentered(hud.role, {tag.x + 4.0f, groupTop + 56.0f, w - 8.0f, 16.0f}, UI::FONT_SMALL, hud.roleColor);
    }
    if (hud.thinking && static_cast<int>(GetTime() * 4.0) % 2 == 0) {
        DrawTextCentered("THINKING", {tag.x + 4.0f, groupTop + 76.0f, w - 8.0f, 16.0f}, UI::FONT_SMALL, UI::ACCENT_CYAN);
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
                      {VS_MODAL.x + (VS_MODAL.width - 130.0f) * 0.5f, VS_MODAL.y + 28.0f, 130.0f, 30.0f});
    DrawRectangleRec({VS_MODAL.x + 36.0f, VS_MODAL.y + 72.0f, VS_MODAL.width - 72.0f, 2.0f}, UI::BG_GRID_LINE);

    std::string tally = std::string(vsAi ? "YOU " : "P1 ") + std::to_string(match->LeftGame().score) +
                        (vsAi ? "  |  CPU " : "  |  P2 ") + std::to_string(match->RightGame().score);
    DrawTextCentered(tally, {VS_MODAL.x + 16.0f, VS_MODAL.y + 88.0f, VS_MODAL.width - 32.0f, 20.0f},
                     UI::FONT_TEXT, UI::CREAM_TITLE);
    if (vsAi) {
        DrawTextCentered(std::string("CPU LEVEL: ") + DifficultyLabel(match->GetDifficulty()),
                         {VS_MODAL.x + 16.0f, VS_MODAL.y + 118.0f, VS_MODAL.width - 32.0f, 18.0f},
                         UI::FONT_LABEL, DifficultyColor(match->GetDifficulty()));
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
    DrawTextCentered(title, {VS_MODAL.x + 20.0f, VS_MODAL.y + 28.0f, VS_MODAL.width - 40.0f, 36.0f},
                     UI::FONT_TITLE, titleColor);

    int seconds = static_cast<int>(match->GetElapsedSeconds());
    char timeText[32];
    std::snprintf(timeText, sizeof(timeText), "TIME %d:%02d", seconds / 60, seconds % 60);
    DrawTextCentered(timeText, {VS_MODAL.x, VS_MODAL.y + 74.0f, VS_MODAL.width, 18.0f},
                     UI::FONT_LABEL, UI::TEXT_MUTED);
    DrawRectangleRec({VS_MODAL.x + 36.0f, VS_MODAL.y + 98.0f, VS_MODAL.width - 72.0f, 2.0f}, UI::BG_GRID_LINE);

    float col1 = VS_MODAL.x + 36.0f;
    float col2 = VS_MODAL.x + 196.0f;
    float rowY = VS_MODAL.y + 112.0f;
    DrawTextLeft(vsAi ? "YOU" : "P1", col1, rowY, UI::FONT_TEXT, UI::ACCENT_CYAN);
    DrawTextLeft(vsAi ? "CPU" : "P2", col2, rowY, UI::FONT_TEXT, vsAi ? UI::ACCENT_RED : UI::ACCENT_ORANGE);
    DrawTextLeft("SCORE " + std::to_string(leftBoard.score), col1, rowY + 28.0f, UI::FONT_LABEL, UI::CREAM_TITLE);
    DrawTextLeft("SCORE " + std::to_string(rightBoard.score), col2, rowY + 28.0f, UI::FONT_LABEL, UI::CREAM_TITLE);
    DrawTextLeft("LINES " + std::to_string(leftBoard.GetLinesCleared()), col1, rowY + 50.0f, UI::FONT_LABEL, UI::TEXT_PRIMARY);
    DrawTextLeft("LINES " + std::to_string(rightBoard.GetLinesCleared()), col2, rowY + 50.0f, UI::FONT_LABEL, UI::TEXT_PRIMARY);
    DrawTextLeft("SENT  " + std::to_string(match->GarbageSentByLeft()), col1, rowY + 72.0f, UI::FONT_LABEL, UI::ACCENT_GREEN);
    DrawTextLeft("SENT  " + std::to_string(match->GarbageSentByRight()), col2, rowY + 72.0f, UI::FONT_LABEL, UI::ACCENT_GREEN);

    auto pressed = [&](int idx, Rectangle r) {
        return versusFocus == idx && ((mouseDown && CheckCollisionPointRec(mouse, r)) || IsKeyDown(KEY_ENTER));
    };
    DrawPanelButton(VS_BTN_MIDDLE, "REMATCH", versusFocus == 0, pressed(0, VS_BTN_MIDDLE));
    DrawModalBackButton(VS_BTN_BOTTOM, versusFocus == 1, pressed(1, VS_BTN_BOTTOM), "MAIN MENU");
}

// ============================================================================
// TWO PLAYERS CONTROLS INTRO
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
        game.Click();
        StartMatch(ScreenState::TwoPlayers, TwoPlayerMatch::BASE_SPEED);
    } else if (triggered == 1) {
        game.OpenMenu();
        state = ScreenState::MainMenu;
    }
}

void UIManager::DrawTwoPlayersIntro() const {
    DrawStarfield(UI::MENU_WINDOW_WIDTH, UI::MENU_WINDOW_HEIGHT, true, true);
    Vector2 mouse = GetMousePosition();
    bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);

    DrawSubscreenHeader(SpriteId::ModeIcon2P, "TWO PLAYERS", 20.0f);

    const Action actions[5] = {Action::Left, Action::Right, Action::Down, Action::Rotate, Action::Drop};
    const char* actionNames[5] = {"LEFT", "RIGHT", "DOWN", "ROTATE", "DROP"};

    auto drawPlayerPanel = [&](Rectangle panel, const char* title, Color accent, const ControlScheme& controls) {
        assets.DrawModalPanel(panel);
        DrawRectangleRec({panel.x + 14.0f, panel.y + 8.0f, panel.width - 28.0f, 2.0f}, Fade(accent, 0.55f));
        assets.DrawSprite(SpriteId::IconPerson, {panel.x + 42.0f, panel.y + 16.0f, 20.0f, 24.0f});
        DrawTextLeft(title, panel.x + 70.0f, panel.y + 22.0f, UI::FONT_BODY, accent);
        DrawRectangleRec({panel.x + 16.0f, panel.y + 48.0f, panel.width - 32.0f, 2.0f}, UI::BG_GRID_LINE);

        for (int i = 0; i < 5; ++i) {
            float rowY = panel.y + 58.0f + i * 31.0f;
            DrawTextLeft(actionNames[i], panel.x + 18.0f, rowY + 6.0f, UI::FONT_LABEL, UI::TEXT_PRIMARY);
            DrawKeyCap({panel.x + panel.width - 96.0f, rowY, 78.0f, 23.0f},
                       controls.KeyLabel(actions[i]), accent);
        }
    };
    drawPlayerPanel(INTRO_PANEL_P1, "PLAYER 1", UI::ACCENT_CYAN, duoMatch->PlayerOneControls());
    drawPlayerPanel(INTRO_PANEL_P2, "PLAYER 2", UI::ACCENT_ORANGE, duoMatch->PlayerTwoControls());

    assets.DrawModalPanel(INTRO_RULES);
    assets.DrawSprite(SpriteId::IconStarGold, {INTRO_RULES.x + 148.0f, INTRO_RULES.y + 12.0f, 16.0f, 16.0f});
    DrawTextLeft("BATTLE RULES", INTRO_RULES.x + 172.0f, INTRO_RULES.y + 14.0f, UI::FONT_LABEL, UI::ACCENT_GOLD);
    DrawRectangleRec({INTRO_RULES.x + 20.0f, INTRO_RULES.y + 34.0f, INTRO_RULES.width - 40.0f, 2.0f}, UI::BG_GRID_LINE);

    const char* rules[3] = {
        "CLEAR 2+ LINES TO SEND GARBAGE",
        "SPEED RISES TOGETHER ON LEVEL UP",
        "CLEAR LINES TO CANCEL INCOMING GARBAGE"
    };
    for (int i = 0; i < 3; ++i) {
        DrawTextCentered(rules[i], {INTRO_RULES.x + 12.0f, INTRO_RULES.y + 44.0f + i * 27.0f,
                                    INTRO_RULES.width - 24.0f, 18.0f},
                         UI::FONT_LABEL, i == 0 ? UI::CREAM_TITLE : UI::TEXT_MUTED);
    }

    bool startPressed = introFocus == 0 &&
        ((mouseDown && CheckCollisionPointRec(mouse, INTRO_BTN_START)) || IsKeyDown(KEY_ENTER));
    assets.DrawSpriteButton(SpriteId::BtnStart, INTRO_BTN_START, introFocus == 0, startPressed);

    bool backPressed = introFocus == 1 &&
        ((mouseDown && CheckCollisionPointRec(mouse, INTRO_BTN_BACK)) || IsKeyDown(KEY_ENTER));
    DrawModalBackButton(INTRO_BTN_BACK, introFocus == 1, backPressed, "BACK");
}
