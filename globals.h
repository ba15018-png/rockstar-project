#ifndef GLOBALS_H
#define GLOBALS_H

#include <chrono>
#include <string>

#include "raylib.h"

// Mechanics
inline std::chrono::steady_clock::time_point startTime;
inline constexpr long long reactionEpsilon = 120; // ms; 240ms in total, but 120ms on either end
inline constexpr long long forgivenessEpsilon = 48; // ms
inline constexpr long long trackSpacing = 3000; // ms; buffer on either end of the track
inline size_t score = 0, combo = 0, maxCombo = 0, misses = 0;

struct Pick {
    KeyboardKey type;
    long long timestamp;
};

// Simple starter chart (no music yet)
inline const size_t track1Size = 24;
inline Pick track1[track1Size] = {
    { KEY_ONE,   500 },
    { KEY_TWO,   1000 },
    { KEY_THREE, 1500 },
    { KEY_FOUR,  2000 },
    { KEY_ONE,   2600 },
    { KEY_TWO,   3100 },
    { KEY_THREE, 3600 },
    { KEY_FOUR,  4100 },
    { KEY_FOUR,  4700 },
    { KEY_THREE, 5200 },
    { KEY_TWO,   5700 },
    { KEY_ONE,   6200 },
    { KEY_ONE,   6800 },
    { KEY_THREE, 7300 },
    { KEY_TWO,   7800 },
    { KEY_FOUR,  8300 },
    { KEY_TWO,   8900 },
    { KEY_ONE,   9400 },
    { KEY_FOUR,  9900 },
    { KEY_THREE, 10400 },
    { KEY_ONE,   11000 },
    { KEY_TWO,   11400 },
    { KEY_THREE, 11800 },
    { KEY_FOUR,  12200 }
};

inline Pick* track = nullptr;
inline size_t trackSize = 0;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f;
inline float unscaledKeySize = 80.0f;
inline float bridgeOffset = 0.85f;
inline float stringWidth = 3.0f;

inline Vector2 screenSize;
inline float screenScale;
inline float keySize;

// Different color for each of the 4 lanes
inline Color laneColors[4] = {
    SKYBLUE,
    MAGENTA,
    GREEN,
    GOLD
};

// Text
inline Font defaultFont;
inline bool hasCustomFont = false;

struct Text {
    std::string str;
    Color color = WHITE;

    Font* font = &defaultFont;
    float size = 32.0f;
    float spacing = 2.0f;

    Vector2 position = { 0.5f, 0.5f };
};

inline Text menuText = {
    "Press Enter to Start",
    WHITE,
    &defaultFont,
    36.0f,
    3.0f,
    { 0.5f, 0.80f }
};

inline Text endSubtitle = {
    "Press Enter to Restart",
    WHITE,
    &defaultFont,
    36.0f,
    3.0f,
    { 0.5f, 0.82f }
};

// Textures
inline Texture2D key1Texture, key2Texture, key3Texture, key4Texture;
inline Texture2D logotypeTexture;
inline bool hasTextures = false;

// Program State
inline enum ProgramState {
    menuState,
    playingState,
    endState
} programState = menuState;

// track.h
inline void loadTrack();
inline void unloadTrack();
inline void resetGame();
inline bool isValidStroke(KeyboardKey key, long long ms);
inline void registerKeyPress(KeyboardKey key);
inline void checkForLateKeys();

// graphics.h
inline void drawText(const Text& text);
inline void InitGraphics();
inline void drawMenu();
inline void drawScore();
inline void drawFretboard();
inline void drawKeys();
inline void drawEndScreen();

// assets.h
inline void loadImages();
inline void unloadImages();
inline void drawTexture(const Texture2D& texture, Vector2 pos, float size);
inline void drawTexture(const Texture2D& texture, Vector2 pos, Vector2 size);
inline void loadFonts();
inline void unloadFonts();

// Utility
inline long long dtmsSince(const std::chrono::time_point<std::chrono::steady_clock> t)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t).count();
}

#endif // GLOBALS_H
