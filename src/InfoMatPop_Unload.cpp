#include "game/file_ref_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/info_mat_pop_globals.h"

void InfoMatPop_Unload(void)
{
    FileRef_Free((FileRef *)(&g_InfoMatPopText));
    TexBank_Free(0x139);
    ResTable_Remove(0x412);
    LayoutRes_Unload(0x412);
}
