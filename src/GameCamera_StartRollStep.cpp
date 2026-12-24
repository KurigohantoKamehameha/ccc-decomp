#include "game/game_camera.h"

extern "C" void GameCamera_StartRollStep(GameCamera* p0, int p1, float x0){ p0->f544 = x0; p0->f548 = p1; p0->flags = (p0->flags | 0x20); }
