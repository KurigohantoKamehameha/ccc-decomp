#include "game/trigger_get.h"
#include "game/trigger_get_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BC238[];

void TriggerGet_ReleasePack(TriggerGet *triggerGet)
{
    LayoutRes_Unload(0x47);
    TexBank_Free(0x108);
    ResTable_Remove(0x1F);
    if (!(((int)triggerGet->mob) == 0)) {
        Mob_Delete((Mob *)triggerGet->mob);
    }
    Pak_Release((int)(&D_089BC238));
}
