#include "game/mode_select.h"
#include "game/file_buf_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

void ModeSelect_Unload(ModeSelect *select)
{
    FileBuf_Release((FileBuffer *)&select->text);
    MenuIndicator_Release(&select->indicator);
    LayoutRes_Unload(0x4B);
    TexBank_Free(0x105);
    ResTable_Remove(0x22);
    if (!((*(int *)&select->mob) == 0)) {
        Mob_Delete((Mob *)(*(int *)&select->mob));
    }
}
