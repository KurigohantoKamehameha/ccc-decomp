#include "game/game_ui_funcs.h"

extern "C" int NamePlate_GetLayer();

int GameUi_GetNamePlateLayer(void)
{
    return NamePlate_GetLayer();
}
