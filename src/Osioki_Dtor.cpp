#include "game/layout.h"
#include "game/osioki.h"
extern "C" char Osioki_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void OsiokiState_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void Osioki_Dtor(struct Osioki *osioki, int f)
{
    if (osioki) {
        osioki->vtable = (void *)Osioki_vtable;
        OsiokiState_Dtor(((char *)&osioki->state), 2);
        FileBuf_Dtor(((char *)&osioki->text), 2);
        Layout_Delete(((char *)&osioki->hpLayout), 2);
        Layout_Delete(((char *)&osioki->sgLayout), 2);
        Layout_Delete(((char *)&osioki->charaLayout), 2);
        Layout_Delete(((char *)&osioki->filterLayout), 2);
        Layout_Delete(((char *)&osioki->cursorLayout), 2);
        Layout_Delete(((char *)&osioki->selectLayout), 2);
        Layout_Delete(((char *)&osioki->startLayout), 2);
        List_Release(osioki, 0);
        if (f & 1) Mem_Free(osioki);
    }
}
