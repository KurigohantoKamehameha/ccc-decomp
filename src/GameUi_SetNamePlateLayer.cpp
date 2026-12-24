#include "game/game_ui_funcs.h"

extern "C" int NamePlate_SetLayer(int);

int GameUi_SetNamePlateLayer(int a)
{
    return NamePlate_SetLayer(a);
}
