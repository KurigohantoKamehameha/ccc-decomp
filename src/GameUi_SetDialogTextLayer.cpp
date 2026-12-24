#include "game/game_ui_funcs.h"

extern "C" int DialogBox_SetTextLayer(int);

void GameUi_SetDialogTextLayer(int a)
{
    DialogBox_SetTextLayer(a);
}
