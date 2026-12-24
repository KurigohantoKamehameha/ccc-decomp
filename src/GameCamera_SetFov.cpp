#include "game/game_camera.h"

extern "C" int Camera_SetFov(void*);
extern "C" int GameCamera_SetFov(GameCamera* p0, float x0){ p0->f54C = x0; int r0 = Camera_SetFov(((char*)p0 + 80)); return r0; }
