#include "game/funcs.h"
#include "game/protos.h"
#include "game/main_menu.h"

extern "C" void MainMenu_IsReturnDone(MainMenu *menu)
{
    Layout_IsMotionStop(((char *)&menu->mainLayout));
}
