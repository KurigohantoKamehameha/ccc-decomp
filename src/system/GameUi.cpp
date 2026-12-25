#include "game/game_ui_funcs.h"
#include "game/dialog_box_funcs.h"
#include "game/name_plate_funcs.h"

void GameUi_SetNamePlateLayer(int layer)
{
    NamePlate_SetLayer(layer);
}

void GameUi_SetDialogTextLayer(int layer)
{
    DialogBox_SetTextLayer(layer);
}

void GameUi_SetDialogFrameLayer(int layer)
{
    DialogBox_SetFrameLayer(layer);
}

int GameUi_GetNamePlateLayer(void)
{
    return NamePlate_GetLayer();
}

int GameUi_GetDialogFrameLayer(void)
{
    return DialogBox_GetFrameLayer();
}
