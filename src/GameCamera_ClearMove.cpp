#include "game/game_camera.h"

extern "C" void GameCamera_ClearMove(GameCamera* p0){ p0->moveDone = 0; p0->moveFrame = 0; }
