#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/game_flags.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/svt_select_state_funcs.h"
#include "game/task_funcs.h"
#include "game/svt_select_globals.h"

extern "C" {

void SvtSelect_Dtor(SvtSelect *select, unsigned int flags)
{
    if (select) {
        select->vtable = &SvtSelect_vtable;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        PopupDialog_Dtor(&select->dialog, 2);
        FileBuf_Dtor((int)((char *)&select->text), 2);
        SvtSelectState_Dtor(((char *)&select->state), 2);
        Layout_Delete(&select->layout, 2);
        Task_Dtor((Task *)select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}
}
