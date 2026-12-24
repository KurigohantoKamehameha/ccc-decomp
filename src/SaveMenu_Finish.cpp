#include "game/save_menu.h"

extern "C" void SaveMenu_Finish(SaveMenu *menu)
{
    menu->finished = 1;
}
