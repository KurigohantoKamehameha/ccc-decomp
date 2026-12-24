#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Task {
    char pad[0x1C];
    int *mode;
} Task;

extern char s_interface_advice_0000_txb[1], s_interface_advice_adv_all_dat[1], s_interface_advice_0000_mob[1];

void Advice_LoadAssets(Advice *advice)
{
    float pos[4];
    int mode;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    TexBank_Load(s_interface_advice_0000_txb, 0x10A, 0);
    LayoutRes_Load(s_interface_advice_adv_all_dat, 0x46, (void *)1);
    mode = 0x1E;
    ResTable_Add(s_interface_advice_0000_mob, 0x1E);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x46, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x46, 1), 0x10A);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x46, 1), 11);
    Task *task = (Task *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(0x46, 1), -1, 0, 0);
    advice->mob = task;
    *task->mode = mode;
}
}
