#include "game/game_camera.h"

void GameCamera_SetBattleMode(GameCamera *o, int mode)
{
    if (o->battleMode != mode) {
        o->prevBattleMode = o->battleMode;
        o->battleMode = mode;
        switch (o->battleMode) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        case 4: break;
        }
    }
}
