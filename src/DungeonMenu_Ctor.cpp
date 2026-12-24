#include "game/layout.h"
#include "game/dungeon_menu_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/dungeon_menu_globals.h"

extern "C" {

int DungeonMenu_Ctor(DungeonMenu *dungeonMenu)
{
    int param_1 = (int)dungeonMenu;
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DungeonMenu_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    ScrollBar_Ctor((ScrollBar *)(param_1 + 0x100));
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 400) = 0xffffffff;
    *(unsigned int *)(param_1 + 0xb0) = 0;
    return param_1;
}
}
