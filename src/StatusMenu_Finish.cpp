#include "game/status_menu.h"

extern "C" void StatusMenu_Finish(StatusMenu *menu)
{
    menu->finished = 1;
}
