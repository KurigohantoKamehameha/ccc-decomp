#include "game/game_camera.h"

extern "C" void Camera_BuildProjection(void*);
extern "C" void GameCamera_BuildProjection(GameCamera* s){ Camera_BuildProjection(((char *)&s->camera)); }
