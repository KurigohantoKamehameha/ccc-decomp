#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

void GameCamera_ClearMove(GameCamera *camera)
{
    camera->moveDone = 0;
    camera->moveFrame = 0;
}
