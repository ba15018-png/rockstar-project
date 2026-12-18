#include "raylib.h"

#include "assets.h"
#include "globals.h"
#include "graphics.h"
#include "track.h"

void update()
{
    switch (programState) {
    case menuState:
        if (IsKeyPressed(KEY_ENTER)) {
            resetGame();
            programState = playingState;
        }
        break;
    case playingState:
        for (int key = KEY_ONE; key <= KEY_FOUR; key++) {
            if (IsKeyPressed(key)) {
                registerKeyPress(static_cast<KeyboardKey>(key));
            }
        }

        checkForLateKeys();

        if (dtmsSince(startTime) > track[trackSize - 1].timestamp + trackSpacing) {
            programState = endState;
        }
        break;
    case endState:
        if (IsKeyPressed(KEY_ENTER)) {
            programState = menuState;
        }
        break;
    }
}

void draw()
{
    switch (programState) {
    case menuState:
        drawMenu();
        break;
    case playingState:
        drawFretboard();
        drawKeys();
        drawScore();
        break;
    case endState:
        drawEndScreen();
        break;
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Rockstar");
    SetTargetFPS(60);

    InitGraphics();
    loadImages();
    loadFonts();
    loadTrack();

    while (!WindowShouldClose()) {
        update();

        BeginDrawing();
        ClearBackground(BLACK);
        draw();
        EndDrawing();
    }

    unloadTrack();
    unloadFonts();
    unloadImages();
    CloseWindow();

    return 0;
}
