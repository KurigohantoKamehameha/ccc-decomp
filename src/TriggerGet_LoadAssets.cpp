#include "game/trigger_get.h"
#include "game/mob.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern char D_089BC1A8[1], D_089BC1CC[1], D_089BC1F8[1], D_089BC218[1], D_089BC228[1];

void TriggerGet_LoadAssets(TriggerGet *triggerGet)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC1A8, 0x108, 0);
    LayoutRes_Load(D_089BC1CC, 0x47, (void *)1);
    ResTable_Add(D_089BC1F8, 0x1F);
    Mob_MoveRootParts(LayoutRes_Get(0x47, 1), (const Vec3A *)v);
    Mob_SetFrame(LayoutRes_Get(0x47, 1), 0x108);
    Mob_SetPriority(LayoutRes_Get(0x47, 1), 0xB);
    triggerGet->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x47, 1), -1, 0, 0);
    *((struct Mob *)triggerGet->mob)->packs = 0x1F;
    k = Mob_FindPart(((struct Mob *)triggerGet->mob)->layout, D_089BC218);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerGet->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerGet->mob)->layout, k, 0, 0x134000C);
    }
    k = Mob_FindPart(((struct Mob *)triggerGet->mob)->layout, D_089BC228);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerGet->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerGet->mob)->layout, k, 0, 0x134000C);
    }
}
}
