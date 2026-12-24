#include "game/trigger_use.h"
#include "game/mob.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern char D_089BC280[1], D_089BC2A8[1], D_089BC2D0[1], D_089BC2F0[1], D_089BC300[1];

void TriggerUse_LoadAssets(TriggerUse *triggerUse)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC280, 0x107, 0);
    LayoutRes_Load(D_089BC2A8, 0x48, (void *)1);
    ResTable_Add(D_089BC2D0, 0x20);
    Sound_LoadBank((Sound *)g_Sound, 0xD4);
    Mob_MoveRootParts(LayoutRes_Get(0x48, 1), (const Vec3A *)v);
    Mob_SetFrame(LayoutRes_Get(0x48, 1), 0x107);
    Mob_SetPriority(LayoutRes_Get(0x48, 1), 0xB);
    triggerUse->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x48, 1), -1, 0, 0);
    *((struct Mob *)triggerUse->mob)->packs = 0x20;
    k = Mob_FindPart(((struct Mob *)triggerUse->mob)->layout, D_089BC2F0);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerUse->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerUse->mob)->layout, k, 0, 0x134000C);
    }
    k = Mob_FindPart(((struct Mob *)triggerUse->mob)->layout, D_089BC300);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerUse->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerUse->mob)->layout, k, 0, 0x134000C);
    }
}
}
