#include "game/game_camera.h"

extern "C" void Camera_GetNear(void*);
extern "C" void GameCamera_GetNear(GameCamera* s){ Camera_GetNear(((char *)&s->camera)); }
