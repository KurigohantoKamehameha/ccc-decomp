#include "game/funcs.h"
#include "game/dungeon_menu.h"
#include "game/layout.h"
extern "C" char DungeonMenu_vtable[1];
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);

extern "C" void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int f)
{
    if (dungeonMenu) {
        dungeonMenu->vtable = DungeonMenu_vtable;
        ScrollBar_Dtor(dungeonMenu->scrollBar, 2);
        Layout_Dtor(dungeonMenu->indicator, 2);
        Task_Dtor(dungeonMenu, 0);
        if (f & 1)
            Mem_Free(dungeonMenu);
    }
}
