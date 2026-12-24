#include "game/game_camera.h"

extern "C" void Camera_ApplyView(void*);
extern "C" void GameCamera_ApplyView(GameCamera* s){ Camera_ApplyView(((char *)&s->camera)); }
