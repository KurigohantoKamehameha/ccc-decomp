#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
extern int SvtSelect_vtable;
extern void PopupDialog_Dtor(void *, int);
extern void SvtSelectState_Dtor(void *, int);

void SvtSelect_Dtor(SvtSelect *select, unsigned int flags)
{
    if (select) {
        select->vtable = &SvtSelect_vtable;
        g_GameState.flags &= ~0x100000;
        PopupDialog_Dtor(((char *)&select->dialog), 2);
        FileBuf_Dtor(((char *)&select->text), 2);
        SvtSelectState_Dtor(((char *)&select->state), 2);
        Layout_Delete(&select->layout, 2);
        List_Release(select, 0);
        if (flags & 1) Mem_Free(select);
    }
}
