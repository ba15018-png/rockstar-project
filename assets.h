#ifndef ASSETS_H
#define ASSETS_H

#include "globals.h"

inline void loadFonts()
{
    if (FileExists("data/fonts/ARCADE_N.TTF")) {
        defaultFont = LoadFontEx("data/fonts/ARCADE_N.TTF", 128, nullptr, 0);
        hasCustomFont = true;
    } else {
        defaultFont = GetFontDefault();
        hasCustomFont = false;
    }
}

inline void unloadFonts()
{
    if (hasCustomFont) {
        UnloadFont(defaultFont);
    }
}

inline void loadImages()
{
    if (FileExists("data/textures/logotype.png")) {
        key1Texture = LoadTexture("data/textures/key1.png");
        key2Texture = LoadTexture("data/textures/key2.png");
        key3Texture = LoadTexture("data/textures/key3.png");
        key4Texture = LoadTexture("data/textures/key4.png");
        logotypeTexture = LoadTexture("data/textures/logotype.png");
        hasTextures = true;
    }
}

inline void unloadImages()
{
    if (hasTextures) {
        UnloadTexture(key1Texture);
        UnloadTexture(key2Texture);
        UnloadTexture(key3Texture);
        UnloadTexture(key4Texture);
        UnloadTexture(logotypeTexture);
    }
}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const float size)
{
    drawTexture(texture, pos, { size, size });
}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const Vector2 size)
{
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    const Rectangle destination = { pos.x, pos.y, size.x, size.y };
    DrawTexturePro(texture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

#endif // ASSETS_H
