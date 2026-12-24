#include "game/game_camera.h"

extern "C" void GameCamera_ClearMove(GameCamera *camera)
{
    camera->moveDone = 0;
    camera->moveFrame = 0;
}
