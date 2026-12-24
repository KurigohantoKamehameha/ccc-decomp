#include "game/layout.h"
#include "game/dungeon_next.h"
extern "C" char DungeonNext_vtable[1];
extern "C" void FileRef_Free(void *);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void Task_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void DungeonNext_Dtor(struct DungeonNext *next, int f)
{
    if (next) {
        next->vtable = (void *)DungeonNext_vtable;
        FileBuf_Release(((char *)&next->text));
        Layout_Release(((char *)&next->layout));
        FileRef_Free(((char *)&next->textData));
        LayoutRes_Unload(0x4E);
        FileBuf_Dtor(((char *)&next->text), 2);
        Layout_Delete(((char *)&next->layout), 2);
        Task_Dtor(next, 0);
        if (f & 1)
            Mem_Free(next);
    }
}
