#include "game/game_ui_funcs.h"

extern "C" int DialogBox_SetTextLayer(int);

int GameUi_SetDialogTextLayer(int a)
{
    return DialogBox_SetTextLayer(a);
}
