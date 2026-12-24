#include "game/beginning.h"
#include "game/sound_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/beginning_funcs.h"
#include "game/layout_res_funcs.h"

extern "C" int g_Sound;
extern "C" char D_089BC468[];
extern "C" int Pak_Release(void *);

int Beginning_ReleasePack(Beginning *p0)
{
    LayoutRes_Unload(0x45);
    TexBank_Free(0x10B);
    ResTable_Remove(0x1D);
    Sound_FreeBank((Sound *)g_Sound, 0x91);
    Sound_FreeBank((Sound *)g_Sound, 0xA9);
    if (!(((int)p0->mob) == 0)) {
        Mob_Delete((Mob *)p0->mob);
    }
    int r6 = Pak_Release((&D_089BC468));
    return r6;
}
