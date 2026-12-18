#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <algorithm>
#include "globals.h"

inline void drawText(const Text& text)
{
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);

    const Vector2 pos = {
        (text.position.x * screenSize.x) - 0.5f * dimensions.x,
        (text.position.y * screenSize.y) - 0.5f * dimensions.y
    };

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics()
{
    screenSize.x = static_cast<float>(GetScreenWidth());
    screenSize.y = static_cast<float>(GetScreenHeight());
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawMenu()
{
    if (hasTextures) {
        float size = std::min(screenSize.x, screenSize.y) * 0.7f;
        Vector2 pos = {
            (screenSize.x - size) * 0.5f,
            (screenSize.y - size) * 0.3f
        };
        drawTexture(logotypeTexture, pos, size);
    } else {
        Text titleText = {
            "ROCKSTAR",
            GOLD,
            &defaultFont,
            72.0f,
            4.0f,
            { 0.5f, 0.35f }
        };
        drawText(titleText);
    }

    Text hintText = {
        "Keys: 1  2  3  4",
        SKYBLUE,
        &defaultFont,
        24.0f,
        2.0f,
        { 0.5f, 0.65f }
    };
    drawText(hintText);
    drawText(menuText);
}

inline void drawScore()
{
    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        28.0f,
        2.0f,
        { 0.18f, 0.15f }
    };
    drawText(scoreText);

    Text comboText = {
        "Combo: " + std::to_string(combo),
        GOLD,
        &defaultFont,
        28.0f,
        2.0f,
        { 0.82f, 0.15f }
    };
    drawText(comboText);
}

inline void drawFretboard()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;

    // Dark background for the 4 lanes
    DrawRectangle(static_cast<int>(xOffset), 0, static_cast<int>(4.0f * keySize), static_cast<int>(screenSize.y), DARKGRAY);

    // 4 vertical lane dividers
    for (int i = 0; i <= 4; ++i) {
        const float lineX = xOffset + i * keySize;
        DrawLineEx({ lineX, 0 }, { lineX, screenSize.y }, stringWidth, WHITE);
    }

    // Bottom hit line
    DrawLineEx({ xOffset, yLimit }, { xOffset + 4.0f * keySize, yLimit }, stringWidth + 2.0f, WHITE);

    // Colored buttons at the bottom for keys 1, 2, 3, 4
    const char* labels[4] = { "1", "2", "3", "4" };
    for (int i = 0; i < 4; ++i) {
        int key = KEY_ONE + i;
        float bx = xOffset + i * keySize + 6.0f;
        float by = yLimit + 8.0f;
        float bw = keySize - 12.0f;
        float bh = 50.0f * screenScale;

        Color btnColor = IsKeyDown(key) ? WHITE : laneColors[i];
        DrawRectangle(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(bw), static_cast<int>(bh), btnColor);
        DrawTextEx(defaultFont, labels[i], { bx + bw * 0.35f, by + bh * 0.25f }, 22.0f * screenScale, 1.0f, BLACK);
    }
}

inline void drawKeys()
{
    const float xOffset = screenSize.x / 2.0f - 2.0f * keySize;
    const float yLimit = screenSize.y * bridgeOffset;
    const float movementSpeed = 0.35f * screenScale; // pixels per ms
    const long long currentTime = dtmsSince(startTime);

    const float tileHeight = 45.0f * screenScale;

    for (size_t i = 0; i < trackSize; i++) {
        const KeyboardKey type = track[i].type;
        if (type == KEY_NULL) continue;

        int lane = type - KEY_ONE;
        if (lane < 0 || lane > 3) continue;

        long long timeUntilHit = track[i].timestamp - currentTime;
        float tileY = yLimit - static_cast<float>(timeUntilHit) * movementSpeed;

        if (tileY + tileHeight < 0 || tileY > screenSize.y) continue;

        float tileX = xOffset + lane * keySize + 6.0f;
        float tileW = keySize - 12.0f;

        DrawRectangle(static_cast<int>(tileX), static_cast<int>(tileY - tileHeight * 0.5f),
                      static_cast<int>(tileW), static_cast<int>(tileHeight), laneColors[lane]);
    }
}

inline void drawEndScreen()
{
    Text resultsText = {
        "Results",
        RED,
        &defaultFont,
        64.0f,
        3.0f,
        { 0.5f, 0.22f }
    };
    drawText(resultsText);

    Text scoreText = {
        "Score: " + std::to_string(score),
        WHITE,
        &defaultFont,
        36.0f,
        2.0f,
        { 0.5f, 0.42f }
    };
    drawText(scoreText);

    Text comboText = {
        "Max Combo: " + std::to_string(maxCombo),
        GOLD,
        &defaultFont,
        30.0f,
        2.0f,
        { 0.5f, 0.52f }
    };
    drawText(comboText);

    Text missText = {
        "Misses: " + std::to_string(misses),
        SKYBLUE,
        &defaultFont,
        30.0f,
        2.0f,
        { 0.5f, 0.62f }
    };
    drawText(missText);

    drawText(endSubtitle);
}

#endif // GRAPHICS_H
