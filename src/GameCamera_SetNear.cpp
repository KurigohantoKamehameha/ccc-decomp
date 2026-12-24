#include "game/game_camera.h"

extern "C" void Camera_SetNear(void*);
extern "C" void GameCamera_SetNear(GameCamera* s){ Camera_SetNear(((char *)&s->camera)); }
