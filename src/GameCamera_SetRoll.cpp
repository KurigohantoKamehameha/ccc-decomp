#include "game/game_camera.h"

extern "C" void GameCamera_SetRoll(GameCamera* p0, float x0){ p0->camera.roll = x0; p0->f540 = x0; p0->camera.dirty = (p0->camera.dirty | 0x2); }
