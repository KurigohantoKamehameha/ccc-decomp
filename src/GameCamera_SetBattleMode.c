#include "game/game_camera.h"

void GameCamera_SetBattleMode(GameCamera *o, int mode)
{
    if (o->f3DC != mode) {
        o->f3E0 = o->f3DC;
        o->f3DC = mode;
        switch (o->f3DC) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        case 4: break;
        }
    }
}
