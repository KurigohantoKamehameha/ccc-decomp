#include "game/game_ui_funcs.h"

extern "C" {
extern int NamePlate_SetLayer(int);
extern int DialogBox_SetTextLayer(int);
extern int DialogBox_SetFrameLayer(int);
extern int NamePlate_GetLayer();
extern int DialogBox_GetFrameLayer();
}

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
