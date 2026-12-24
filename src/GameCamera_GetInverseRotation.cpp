#include "game/game_camera.h"

extern "C" void Camera_GetInverseRotation(void*);
extern "C" void GameCamera_GetInverseRotation(GameCamera* s){ Camera_GetInverseRotation(((char *)&s->camera)); }
