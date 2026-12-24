extern "C" {
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
}



static inline int ClampMode(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low) result = low;
    else if (value > high) result = high;
    else result = value;
    return result;
}

extern "C" int GameCamera_SetViewMode(GameCamera *view, int mode, unsigned char force)
{

    if (view->f3E8 == mode && !force) return 0;
    int result = 1;
    view->f3E8 = ClampMode(mode, 1, 2);
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    BattleCameraData *settings = battle->camera;
    switch (view->f3E8) {
    case 1:
        view->f3E4 = settings->f10;
        view->f3EC = 1;
        break;
    case 2:
        view->f3E4 = settings->f1C;
        view->f3EC = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
