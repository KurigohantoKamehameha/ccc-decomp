#include "game/funcs.h"
#include "game/game_camera.h"
extern "C" void GameCamera_ApplyViewport(GameCamera* s){ Camera_ApplyViewport(((char *)&s->camera)); }
