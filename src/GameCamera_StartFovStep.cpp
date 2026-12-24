#include "game/game_camera.h"

extern "C" void GameCamera_StartFovStep(GameCamera* p0, int p1, float x0){ p0->f550 = x0; p0->f554 = p1; p0->flags = (p0->flags | 0x20); }
