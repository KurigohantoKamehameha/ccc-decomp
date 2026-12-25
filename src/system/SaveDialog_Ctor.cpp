#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, char *, int);

SaveDialog *SaveDialog_Ctor(SaveDialog *saveDialog)
{
    saveDialog->info =
        Heap_NewOrFail(Heap_Get(3), 0x67418, 2, 4, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
    memset(saveDialog->info, 0, 0x67418);
    saveDialog->mode = -1;
    saveDialog->active = 0;
    saveDialog->done = 0;
    saveDialog->icon0Buffer = 0;
    saveDialog->icon0Size = 0;
    saveDialog->icon1Buffer = 0;
    saveDialog->icon1Size = 0;
    saveDialog->pictureBuffer = 0;
    saveDialog->pictureSize = 0;
    saveDialog->soundBuffer = 0;
    saveDialog->soundSize = 0;
    saveDialog->dataSize = 0;
    return saveDialog;
}
}
