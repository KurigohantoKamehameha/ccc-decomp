extern "C" {
#include "game/battle.h"
#include "game/battle_camera.h"
}

struct ViewMode {
    char pad00[0x3E4];
    float value;
    int mode;
    unsigned char first;
};

static inline int ClampMode(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low) result = low;
    else if (value > high) result = high;
    else result = value;
    return result;
}

extern "C" int GameCamera_SetViewMode(ViewMode *view, int mode, unsigned char force)
{

    if (view->mode == mode && !force) return 0;
    int result = 1;
    view->mode = ClampMode(mode, 1, 2);
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    BattleCameraData *settings = battle->camera;
    switch (view->mode) {
    case 1:
        view->value = settings->f10;
        view->first = 1;
        break;
    case 2:
        view->value = settings->f1C;
        view->first = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
