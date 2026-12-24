#include "game/funcs.h"
#include "game/dungeon_menu.h"
#include "game/layout.h"
extern "C" char DungeonMenu_vtable[1];
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);

extern "C" void DungeonMenu_Dtor(struct DungeonMenu *t, int f)
{
    if (t) {
        t->vtable = DungeonMenu_vtable;
        ScrollBar_Dtor(t->scrollBar, 2);
        Layout_Dtor(t->indicator, 2);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
