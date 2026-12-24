#include "game/trigger_use.h"
#include "game/sound_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"
#include "game/sound_globals.h"

extern "C" char D_089BC310[];

void TriggerUse_ReleasePack(TriggerUse *triggerUse)
{
    Sound_StopStream((Sound *)g_Sound);
    LayoutRes_Unload(0x48);
    TexBank_Free(0x107);
    ResTable_Remove(0x20);
    Sound_FreeBank((Sound *)g_Sound, 0xD4);
    if (!(((int)triggerUse->mob) == 0)) {
        Mob_Delete((Mob *)triggerUse->mob);
    }
    Pak_Release((int)(&D_089BC310));
}
