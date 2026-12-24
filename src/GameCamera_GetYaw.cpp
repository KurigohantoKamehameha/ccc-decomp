#include "game/game_camera.h"

extern "C" void Camera_GetYaw(void*);
extern "C" void GameCamera_GetYaw(GameCamera* s){ Camera_GetYaw(((char *)&s->camera)); }
