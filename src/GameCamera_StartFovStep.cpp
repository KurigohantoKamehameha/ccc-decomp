#include "game/game_camera.h"

extern "C" void GameCamera_StartFovStep(GameCamera* p0, int p1, float x0){ p0->fovStep = x0; p0->fovFrames = p1; p0->flags = (p0->flags | 0x20); }
