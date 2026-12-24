#include "game/game_camera.h"

extern "C" void Camera_GetFar(void*);
extern "C" void GameCamera_GetFar(GameCamera* s){ Camera_GetFar(((char *)&s->camera)); }
