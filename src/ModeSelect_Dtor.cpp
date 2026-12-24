#include "game/funcs.h"
#include "game/layout.h"
#include "game/mode_select.h"
extern "C" char ModeSelect_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ModeSelect_Unload(void *);
extern "C" int g_ModeSelect;

extern "C" void ModeSelect_Dtor(struct ModeSelect *select, int f)
{
    if (select) {
        select->vtable = (void *)ModeSelect_vtable;
        ModeSelect_Unload(select);
        g_ModeSelect = 0;
        PopupDialog_Dtor(((char *)&select->dialog), 2);
        FileBuf_Dtor(((char *)&select->text), 2);
        Layout_Dtor(((char *)&select->indicator), 2);
        Task_Dtor(select, 0);
        if (f & 1)
            Mem_Free(select);
    }
}
