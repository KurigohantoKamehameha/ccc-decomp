#include "game/game_ui_funcs.h"

extern "C" int DialogBox_SetFrameLayer(int);

int GameUi_SetDialogFrameLayer(int a)
{
    return DialogBox_SetFrameLayer(a);
}
