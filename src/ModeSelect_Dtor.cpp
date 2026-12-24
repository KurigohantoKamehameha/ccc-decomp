#include "game/layout.h"
#include "game/mode_select.h"
#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/mode_select_globals.h"
extern "C" char ModeSelect_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void ModeSelect_Dtor(ModeSelect *select, int f)
{
    if (select) {
        select->vtable = (void *)ModeSelect_vtable;
        ModeSelect_Unload(select);
        g_ModeSelect = 0;
        PopupDialog_Dtor(&select->dialog, 2);
        FileBuf_Dtor((int)((char *)&select->text), 2);
        Layout_Dtor(((char *)&select->indicator), 2);
        Task_Dtor((Task *)select, 0);
        if (f & 1)
            Mem_Free(select);
    }
}
