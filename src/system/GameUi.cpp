#include "game/game_ui_funcs.h"
#include "game/dialog_box_funcs.h"
#include "game/name_plate_funcs.h"

void GameUi_SetNamePlateLayer(int a)
{
    NamePlate_SetLayer(a);
}

void GameUi_SetDialogTextLayer(int a)
{
    DialogBox_SetTextLayer(a);
}

void GameUi_SetDialogFrameLayer(int a)
{
    DialogBox_SetFrameLayer(a);
}

int GameUi_GetNamePlateLayer(void)
{
    return NamePlate_GetLayer();
}

int GameUi_GetDialogFrameLayer(void)
{
    return DialogBox_GetFrameLayer();
}
