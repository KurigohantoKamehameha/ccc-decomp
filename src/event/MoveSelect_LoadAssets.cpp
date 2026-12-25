#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/move_select_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern char D_089BCCB8[1];
extern char D_089BCCD8[1];
extern char D_089BCCF8[1];

void MoveSelect_LoadAssets(void)
{
    int iVar1;
    void *pvVar2;
    float local_20[4];

    local_20[0] = 240.0;
    local_20[1] = 136.0;
    local_20[2] = 0.0;
    LayoutRes_Load(D_089BCCB8, 0x41, (void *)0x1);
    TexBank_Load(D_089BCCD8, 0x112, 0);
    ResTable_Add(D_089BCCF8, 0x18);
    iVar1 = (int)LayoutRes_Get(0x41, 1);
    Mob_MoveRootParts((Script *)iVar1, (const Vec3A *)local_20);
    pvVar2 = (void *)LayoutRes_Get(0x41, 1);
    Mob_SetFrame((Script *)pvVar2, 0x112);
    pvVar2 = (void *)LayoutRes_Get(0x41, 1);
    Mob_SetPriority((Script *)pvVar2, 0xc);
    return;
}
}
