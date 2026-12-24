#include "game/title_screen.h"
#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/title_funcs.h"
extern "C" char Title_vtable[1];

void Title_Dtor(Title *title, int f)
{
    if (title) {
        title->vtable = (void *)Title_vtable;
        Title_DeleteEffects(title);
        FileBuf_Dtor((int)((char *)&title->text), 2);
        Task_Dtor((Task *)title, 0);
        if (f & 1)
            Mem_Free(title);
    }
}
