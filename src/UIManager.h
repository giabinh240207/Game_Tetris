#pragma once
#include <array>
#include <memory>
#include <string>
#include <raylib.h>
#include "AssetManager.h"
#include "Game.h"
#include "ScoreStore.h"
#include "VersusMatch.h"

enum class ScreenState {
    MainMenu,
    SoloDifficulty,
    Playing,
    Paused,
    GameOver,
    Settings,
    Guide,
    TwoPlayers,
    PlayVsAI,
    HighScores
};

enum class WindowLayout {
    None,
    PortraitMenu,   // 600 x 680 (Balanced Menu screens matching Solo window)
    SoloGame,       // 600 x 680 (Balanced 1P board + HUD)
    VersusArena     // 840 x 680 (Expanded 2P / AI dual arena)
};

struct BgParticle {
    float x = 0.0f;
    float y = 0.0f;
    float speed = 0.0f;
    int tileId = 1;
    float size = 18.0f;
};

class UIManager {
public:
    UIManager(Game& gameRef, AssetManager& assetsRef, ScoreStore& scoresRef);

    void Update();
    void Draw();
    bool ShouldExit() const { return shouldExit; }

private:
    void SyncWindowLayout();
    WindowLayout DesiredLayoutFor(ScreenState target) const;

    // Update handlers
    void UpdateMainMenu(Vector2 mouse, bool clicked, bool mouseDown);
    void UpdateSoloDifficulty(Vector2 mouse, bool clicked);
    void UpdatePlaying(Vector2 mouse, bool clicked);
    void UpdatePaused(Vector2 mouse, bool clicked);
    void UpdateGameOver(Vector2 mouse, bool clicked);
    void UpdateSettings(Vector2 mouse, bool clicked);
    void UpdateGuide(Vector2 mouse, bool clicked);
    void UpdateVersusPreview(Vector2 mouse, bool clicked);
    void UpdateHighScores(Vector2 mouse, bool clicked);
    void UpdateVersusMatch(Vector2 mouse, bool clicked);

    // Draw handlers
    void DrawPortraitBackdrop(bool drawCenterShowcase) const;
    void DrawMainMenu() const;
    void DrawSoloDifficulty() const;
    void DrawSoloGameplay() const;
    void DrawPauseOverlay() const;
    void DrawGameOverOverlay() const;
    void DrawSettingsScreen() const;
    void DrawGuideScreen() const;
    void DrawVersusPreview(bool isAiMode) const;
    void DrawHighScoresScreen() const;
    void DrawVersusMatch() const;
    void DrawVersusPlayerHud() const;
    void DrawVersusCpuHud() const;
    void DrawVersusPauseOverlay() const;
    void DrawVersusResultOverlay() const;
    void DrawPanelButton(Rectangle bounds, const char* label, bool focused, bool pressed) const;

    // Helpers
    void StartSoloGame(Difficulty diff);
    void StartVersusMatch(Difficulty diff);
    void LeaveVersusToMenu();
    void OpenSettingsFrom(ScreenState origin);
    bool EventTriggered(double interval);

    void DrawTextCentered(const std::string& text, Rectangle bounds, float fontSize, Color color) const;
    void DrawTextLeft(const std::string& text, float x, float y, float fontSize, Color color) const;
    void DrawModalBackButton(Rectangle bounds, bool hovered, bool pressed, const char* label = "BACK") const;
    void DrawVolumeBar(Rectangle bounds, float value, bool enabled, bool active) const;

    static const char* DifficultyLabel(Difficulty diff);
    static const char* DifficultySpeedDesc(Difficulty diff);
    static Color DifficultyColor(Difficulty diff);

    Game& game;
    AssetManager& assets;
    ScoreStore& scores;
    std::unique_ptr<VersusMatch> versus;   // Chế độ PLAY VS AI (bàn người + bàn máy)

    ScreenState state = ScreenState::MainMenu;
    ScreenState settingsOrigin = ScreenState::MainMenu;
    WindowLayout activeLayout = WindowLayout::None;
    int currentWinW = UI::MENU_WINDOW_WIDTH;
    int currentWinH = UI::MENU_WINDOW_HEIGHT;
    bool shouldExit = false;

    int menuFocus = 0;         // 0=1P, 1=2P, 2=AI, 3=Settings, 4=Guide
    int diffFocus = 0;         // 0=Easy, 1=Medium, 2=Hard, 3=Back
    int pauseFocus = 0;        // 0=Start(Resume), 1=Retry, 2=Settings, 3=Menu
    int gameOverFocus = 0;     // 0=Retry, 1=Menu
    int versusFocus = 0;       // Pause: 0=Resume, 1=Restart, 2=Menu | Result: 0=Rematch, 1=Menu
    bool difficultyForVersus = false;  // Màn chọn độ khó đang mở cho PLAY VS AI

    int settingsTab = 0;       // 0=Audio, 1=Keys
    int settingsRow = 0;
    int capturingKeyIndex = -1;
    std::string settingsNotice;

    int scoreFilter = -1;

    std::string profileName;
    std::string profileDraft;
    bool editingProfile = false;

    double lastDropUpdateTime = 0.0;
    int preGameBestScore = 0;
    bool newRecordAchieved = false;

    std::array<BgParticle, 8> bgParticles = {};
};
