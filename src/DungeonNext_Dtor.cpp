#include "game/layout.h"
#include "game/dungeon_next.h"
#include "game/dungeon_next_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char DungeonNext_vtable[1];

void DungeonNext_Dtor(DungeonNext *next, int f)
{
    if (next) {
        next->vtable = (void *)DungeonNext_vtable;
        FileBuf_Release((FileBuffer *)&next->text);
        Layout_Release(&next->layout);
        FileRef_Free((FileRef *)&next->textData);
        LayoutRes_Unload(0x4E);
        FileBuf_Dtor((int)((char *)&next->text), 2);
        Layout_Delete(&next->layout, 2);
        Task_Dtor((Task *)next, 0);
        if (f & 1)
            Mem_Free(next);
    }
}
