#include "game/game_camera.h"

extern "C" void Camera_BuildView(void*);
extern "C" void GameCamera_BuildView(GameCamera* s){ Camera_BuildView(((char *)&s->camera)); }
