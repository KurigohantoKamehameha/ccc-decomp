#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"
#include "game/minimap_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char DungeonHud_vtable[1];
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void DungeonHud_Dtor(DungeonHud *dungeonHud, int f)
{
    if (dungeonHud) {
        dungeonHud->vtable = (void *)DungeonHud_vtable;
        FileBuf_Release((FileBuffer *)((char *)dungeonHud + 0x164));
        Minimap_Release((MinimapMarks *)((char *)dungeonHud + 0x150));
        PopupDialog_Dtor((PopupDialog *)((char *)dungeonHud + 0x14C0), 2);
        FileBuf_Dtor((int)((char *)dungeonHud + 0x164), 2);
        __vec_delete(((char *)dungeonHud + 0x60), 3, 0x50, Surface_Dtor, 0, 0);
        Task_Dtor((Task *)dungeonHud, 0);
        if (f & 1)
            Mem_Free(dungeonHud);
    }
}
