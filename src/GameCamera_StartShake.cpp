#include "game/vec_copy.h"

typedef struct GameCamera
{
    char pad00[0x48];
    unsigned flags;
    char pad4C[0x330 - 0x4C];
    Pos3 center, point;
    char pad350[0x190];
    Pos3 startPoint, startCenter;
    int elapsed, duration;
    float first, second;
    int mode;
    char pad514[0x10];
    unsigned char immediate;
} GameCamera;

extern "C" {
extern int g_CameraShakeFrame;
extern float g_CameraShakePhaseX, g_CameraShakePhaseY;

void GameCamera_StartShake(GameCamera *state, int mode, int duration, float first, float second)
{
    GameCamera *stateValue = state;
    state->startPoint = Pos3(state->point);
    stateValue->startCenter = Pos3(stateValue->center);
    state->mode = mode;
    if (duration == -1)
        state->immediate = 1;
    else {
        state->duration = duration;
        state->elapsed = 0;
    }
    state->first = first;
    state->second = second;
    g_CameraShakeFrame = 0;
    g_CameraShakePhaseX = 0.0f;
    g_CameraShakePhaseY = 0.0f;
    state->flags |= 0x20;
}
}
