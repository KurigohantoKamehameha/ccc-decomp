#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

extern "C" {
void GameCamera_SetBattleMode(GameCamera *camera, int mode)
{
    if (camera->battleMode != mode) {
        camera->prevBattleMode = camera->battleMode;
        camera->battleMode = mode;
        switch (camera->battleMode) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        }
    }
}
}
