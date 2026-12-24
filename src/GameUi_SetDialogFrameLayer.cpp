#include "game/game_ui_funcs.h"

extern "C" int DialogBox_SetFrameLayer(int);

void GameUi_SetDialogFrameLayer(int a)
{
    DialogBox_SetFrameLayer(a);
}
