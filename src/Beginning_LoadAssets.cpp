#include "game/beginning.h"
#include "game/mob.h"
#include "game/beginning_funcs.h"
#include "game/day_funcs.h"
#include "game/hud_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern char D_089BC3F0[1], D_089BC410[1], D_089BC430[1], D_089BC450[1], D_089BC45C[1];

void Beginning_LoadAssets(Beginning *o)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC3F0, 0x10B, 0);
    LayoutRes_Load(D_089BC410, 0x45, (void *)1);
    ResTable_Add(D_089BC430, 0x1D);
    Mob_MoveRootParts(LayoutRes_Get(0x45, 1), (const Vec3A *)v);
    Mob_SetFrame(LayoutRes_Get(0x45, 1), 0x10B);
    Mob_SetPriority(LayoutRes_Get(0x45, 1), 0xB);
    Sound_LoadBank((Sound *)g_Sound, 0x91);
    Sound_LoadBank((Sound *)g_Sound, 0xA9);
    o->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x45, 1), -1, 0, 0);
    *((struct Mob *)o->mob)->packs = 0x1D;
    Hud_SetRemainingDigits(o, Beginning_GetRemainingCount(o, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)o->mob)->layout, D_089BC450);
    if (k != -1)
        Mob_SetPartImage(((struct Mob *)o->mob)->layout, k, 0, Beginning_GetRoundImage(o, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)o->mob)->layout, D_089BC45C);
    if (k != -1)
        Mob_SetPartImage(((struct Mob *)o->mob)->layout, k, 0, Beginning_GetRoundImage(o, Day_GetRound()));
}
}
