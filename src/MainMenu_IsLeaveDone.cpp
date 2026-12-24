#include "game/layout.h"
#include "game/main_menu.h"

extern "C" int Layout_IsMotionStopAt(Layout *, int);

extern "C" int MainMenu_IsLeaveDone(MainMenu *menu)
{
    int result = Layout_IsMotionStopAt((Layout *)((char *)&menu->mainLayout), 1);
    return result;
}
