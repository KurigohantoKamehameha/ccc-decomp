#include "game/dungeon_menu.h"
#include "game/layout.h"
#include "game/dungeon_menu_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"
extern "C" char DungeonMenu_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int f)
{
    if (dungeonMenu) {
        dungeonMenu->vtable = DungeonMenu_vtable;
        ScrollBar_Dtor(dungeonMenu->scrollBar, 2);
        Layout_Dtor(dungeonMenu->indicator, 2);
        Task_Dtor((Task *)dungeonMenu, 0);
        if (f & 1)
            Mem_Free(dungeonMenu);
    }
}
