#include "game/funcs.h"
#include "game/game_over.h"
extern "C" char GameOver_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void PopupDialog_Dtor(void *, int);

extern "C" void GameOver_Dtor(struct GameOver *over, int f)
{
    if (over) {
        over->vtable = (void *)GameOver_vtable;
        FileBuf_Release(((char *)&over->text));
        FileBuf_Dtor(((char *)&over->text), 2);
        PopupDialog_Dtor(((char *)&over->dialog), 2);
        Task_Dtor(over, 0);
        if (f & 1)
            Mem_Free(over);
    }
}
