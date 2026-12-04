#pragma once
#include <string>
#include <raylib.h>
#include "AssetManager.h"
#include "Game.h"
#include "ScoreStore.h"

enum class ScreenState {
    MainMenu,
    SoloDifficulty,
    Playing,
    Paused,
    GameOver,
    Settings,
    HowToPlay,
    VsFriend,
    VsAi,
    HighScores
};

class UIManager {
public:
    UIManager(Game& gameRef, AssetManager& assetsRef, ScoreStore& scoresRef);

    void Update();
    void Draw();
    bool ShouldExit() const { return shouldExit; }

private:
    // Per-screen update handlers
    void UpdateMainMenu(Vector2 mouse, bool clicked);
    void UpdateSoloDifficulty(Vector2 mouse, bool clicked);
    void UpdatePlaying(Vector2 mouse, bool clicked);
    void UpdatePaused(Vector2 mouse, bool clicked);
    void UpdateGameOver(Vector2 mouse, bool clicked);
    void UpdateSettings(Vector2 mouse, bool clicked);
    void UpdateHowToPlay(Vector2 mouse, bool clicked);
    void UpdateComingSoonMode(Vector2 mouse, bool clicked);
    void UpdateHighScores(Vector2 mouse, bool clicked);

    // Per-screen draw handlers
    void DrawMainMenu() const;
    void DrawSoloDifficulty() const;
    void DrawGameplayScreen() const;
    void DrawPauseModal() const;
    void DrawGameOverModal() const;
    void DrawSettingsScreen() const;
    void DrawHowToPlayScreen() const;
    void DrawComingSoonScreen(bool isAiMode) const;
    void DrawHighScoresScreen() const;

    // Helpers
    void StartSoloGame(Difficulty diff);
    void OpenSettingsFrom(ScreenState origin);
    void ToggleMasterAudio();
    bool EventTriggered(double interval);

    void DrawTextCentered(const std::string& text, Rectangle bounds, float fontSize, Color color) const;
    void DrawTextLeft(const std::string& text, float x, float y, float fontSize, Color color) const;
    void DrawArcadeButton(Rectangle bounds, const std::string& label, bool selected,
                          float fontSize = UI::FONT_BUTTON, Color textColor = UI::TEXT_PRIMARY) const;
    void DrawBackButton(Rectangle bounds, bool selected) const;
    void DrawKeyCap(Rectangle bounds, const std::string& label, Color accent = UI::ACCENT_CYAN) const;
    void DrawVolumeBar(Rectangle bounds, float value, bool enabled, bool highlighted) const;

    static const char* DifficultyLabel(Difficulty diff);
    static const char* DifficultySubtitle(Difficulty diff);
    static Color DifficultyColor(Difficulty diff);

    Game& game;
    AssetManager& assets;
    ScoreStore& scores;

    ScreenState state = ScreenState::MainMenu;
    ScreenState settingsOrigin = ScreenState::MainMenu;
    bool shouldExit = false;

    // Menu & modal keyboard cursors
    int mainMenuIndex = 0;
    int difficultyIndex = 0;
    int pauseMenuIndex = 0;
    int gameOverIndex = 0;
    int settingsTab = 0;       // 0 = Audio & FX, 1 = Keybinds
    int settingsRow = 0;       // Keyboard navigation row inside Settings
    int capturingKeyIndex = -1;
    std::string settingsNotice;

    int guideTab = 0;          // 0 = Controls & Scoring, 1 = Live Demo
    int tutorialLesson = 0;
    int tutorialStep = 0;
    double tutorialStartedAt = 0.0;

    int scoreFilter = -1;      // -1 = ALL, 0 = Easy, 1 = Medium, 2 = Hard

    // Player profile
    std::string profileName;
    std::string profileDraft;
    bool editingProfile = false;

    // Timing & score tracking
    double lastDropUpdateTime = 0.0;
    int preGameBestScore = 0;
    bool newRecordAchieved = false;
    bool scoreSaveFailed = false;
};
