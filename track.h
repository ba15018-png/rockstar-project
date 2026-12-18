#ifndef TRACK_H
#define TRACK_H

#include <cstdlib>
#include "globals.h"

inline void loadTrack()
{
    if (track != nullptr) {
        delete[] track;
    }
    trackSize = track1Size;
    track = new Pick[trackSize];
    for (size_t i = 0; i < trackSize; i++) {
        track[i] = track1[i];
    }
}

inline void unloadTrack()
{
    delete[] track;
    track = nullptr;
}

inline void resetGame()
{
    score = 0;
    combo = 0;
    maxCombo = 0;
    misses = 0;
    loadTrack();
    startTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(trackSpacing);
}

inline bool isValidStroke(KeyboardKey key, long long ms)
{
    for (size_t i = 0; i < trackSize; i++) {
        if (track[i].type == key) {
            if (std::abs(ms - track[i].timestamp) < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                return true;
            }
        }
    }
    return false;
}

inline void registerKeyPress(KeyboardKey key)
{
    if (isValidStroke(key, dtmsSince(startTime))) {
        combo++;
        if (combo > maxCombo) {
            maxCombo = combo;
        }
        score += 100 + combo * 10;
    } else {
        combo = 0;
    }
}

inline void checkForLateKeys()
{
    const long long ms = dtmsSince(startTime);
    for (size_t i = 0; i < trackSize; i++) {
        if (track[i].type != KEY_NULL && ms > track[i].timestamp) {
            if (ms - track[i].timestamp > reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                misses++;
                combo = 0;
            }
        }
    }
}

#endif // TRACK_H
