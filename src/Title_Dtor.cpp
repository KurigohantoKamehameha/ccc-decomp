#include "game/funcs.h"
#include "game/title_screen.h"
extern "C" char Title_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Title_DeleteEffects(void *);

extern "C" void Title_Dtor(struct Title *title, int f)
{
    if (title) {
        title->vtable = (void *)Title_vtable;
        Title_DeleteEffects(title);
        FileBuf_Dtor(((char *)&title->text), 2);
        Task_Dtor(title, 0);
        if (f & 1)
            Mem_Free(title);
    }
}
