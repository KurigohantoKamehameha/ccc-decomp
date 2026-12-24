extern "C" {
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
#include "game/battle_funcs.h"
#include "game/game_camera_funcs.h"
}

static inline int ClampMode(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low)
        result = low;
    else if (value > high)
        result = high;
    else
        result = value;
    return result;
}

int GameCamera_SetViewMode(GameCamera *view, int mode, unsigned char force)
{
    if (view->viewMode == mode && !force)
        return 0;
    int result = 1;
    view->viewMode = ClampMode(mode, 1, 2);
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    BattleCameraData *settings = battle->camera;
    switch (view->viewMode) {
    case 1:
        view->aroundAngle = settings->viewAngle1;
        view->viewSide = 1;
        break;
    case 2:
        view->aroundAngle = settings->viewAngle2;
        view->viewSide = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
