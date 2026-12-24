#include "game/funcs.h"
#include "game/dungeon_hud.h"
extern "C" char DungeonHud_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void Minimap_Release(void *);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void Surface_Dtor(void);

extern "C" void DungeonHud_Dtor(struct DungeonHud *t, int f)
{
    if (t) {
        t->vtable = (void *)DungeonHud_vtable;
        FileBuf_Release(((char *)t + 0x164));
        Minimap_Release(((char *)t + 0x150));
        PopupDialog_Dtor(((char *)t + 0x14C0), 2);
        FileBuf_Dtor(((char *)t + 0x164), 2);
        __vec_delete(((char *)t + 0x60), 3, 0x50, Surface_Dtor, 0, 0);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
