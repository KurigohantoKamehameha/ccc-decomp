#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/game_flags.h"

extern "C" {
extern int SvtSelect_vtable;
extern void PopupDialog_Dtor(void *, int);
extern void SvtSelectState_Dtor(void *, int);

void SvtSelect_Dtor(SvtSelect *select, unsigned int flags)
{
    if (select) {
        select->vtable = &SvtSelect_vtable;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        PopupDialog_Dtor(((char *)&select->dialog), 2);
        FileBuf_Dtor((int)((char *)&select->text), 2);
        SvtSelectState_Dtor(((char *)&select->state), 2);
        Layout_Delete((int)&select->layout, 2);
        Task_Dtor(select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}
}
