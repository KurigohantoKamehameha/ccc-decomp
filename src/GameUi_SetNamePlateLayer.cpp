#include "game/game_ui_funcs.h"

extern "C" int NamePlate_SetLayer(int);

void GameUi_SetNamePlateLayer(int a)
{
    NamePlate_SetLayer(a);
}
