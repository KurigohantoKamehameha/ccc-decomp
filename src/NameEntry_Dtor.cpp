#include "game/layout.h"
#include "game/char_table_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/name_entry_res_funcs.h"
#include "game/name_entry_state_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"

struct Scr {
    char p[0x44];
    void *vtable;
};

extern "C" {
extern char NameEntry_vtable[1];
}

struct H {
    int flags;
    char *self;

    H(char *s, int f)
    {
        self = s;
        flags = f;
    }
};

void NameEntry_Dtor(char *self, int flags)
{
    int g = flags;
    char *q = self;
    if (q) {
        char *v = q;
        H h(q, g);
        q = NameEntry_vtable;
        ((Scr *)v)->vtable = q;
        char *a = (char *)v + 0x1F0;
        ScrollBar_Release(a);
        q = h.self;
        char *c = q + 0x28C;
        CharTable_Clear((CharTable *)c);
        q = h.self;
        Layout *l = (Layout *)(q + 0x60);
        Layout_Release(l);
        q = h.self;
        NameEntry_Unload((NameEntry *)q);
        q = h.self;
        NameEntryState_Dtor(q + 0x2A8, 2);
        CharTable_Dtor((CharTable *)c, 2);
        q = h.self;
        FileBuf_Dtor((int)(q + 0x280), 2);
        ScrollBar_Dtor(a, 2);
        q = h.self;
        PopupDialog_Dtor((PopupDialog *)(q + 0xC0), 2);
        Layout_Delete(l, 2);
        q = h.self;
        NameEntryRes_Dtor(q + 0x48, 2);
        q = h.self;
        Task_Dtor((Task *)q, 0);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
