extern "C" {
#include "game/battle.h"
}

struct ViewMode {
    char pad00[0x3E4];
    float value;
    int mode;
    unsigned char first;
};

struct ViewSettings {
    char pad00[0x10];
    float first;
    char pad14[8];
    float second;
};

static inline int ClampMode(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low) result = low;
    else if (value > high) result = high;
    else result = value;
    return result;
}

extern "C" int func_0882D370(ViewMode *view, int mode, unsigned char force)
{

    if (view->mode == mode && !force) return 0;
    int result = 1;
    view->mode = ClampMode(mode, 1, 2);
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    ViewSettings *settings = (ViewSettings *)battle->table;
    switch (view->mode) {
    case 1:
        view->value = settings->first;
        view->first = 1;
        break;
    case 2:
        view->value = settings->second;
        view->first = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
