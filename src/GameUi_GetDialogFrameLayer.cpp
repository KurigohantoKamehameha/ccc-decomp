#include "game/game_ui_funcs.h"

extern "C" int DialogBox_GetFrameLayer();

int GameUi_GetDialogFrameLayer(void)
{
    return DialogBox_GetFrameLayer();
}
