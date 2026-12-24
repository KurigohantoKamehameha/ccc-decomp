#include "game/game_camera.h"

extern "C" void Camera_ApplyProjection(void*);
extern "C" void GameCamera_ApplyProjection(GameCamera* s){ Camera_ApplyProjection(((char *)&s->camera)); }
