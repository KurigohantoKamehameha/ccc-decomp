#include "game/game_camera.h"

extern "C" void Camera_SetFar(void*);
extern "C" void GameCamera_SetFar(GameCamera* s){ Camera_SetFar(((char *)&s->camera)); }
