#include "game/load_screen.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/load_screen_globals.h"

extern "C" {
extern char s_interface_cmn_i_load_txb[1];
extern char s_interface_cmn_i_load_dat[1];
extern char s_interface_cmn_i_load_mob[1];

typedef struct LoadingMob {
    unsigned int flags;
    char pad04[0x18];
    unsigned int *animation;
} LoadingMob;

void LoadScreen_LoadAssets(void)
{
    int layoutId;
    void *resource;
    void *memory;
    unsigned int layoutIdForMob;
    LoadingMob *mob;
    float position[4];

    position[0] = 240.0;
    position[1] = 136.0;
    position[2] = 0.0;
    TexBank_Load(s_interface_cmn_i_load_txb, 0x14, 0);
    LayoutRes_Load(s_interface_cmn_i_load_dat, 0x26, (void *)0x1);
    ResTable_Add(s_interface_cmn_i_load_mob, 0x11);
    layoutId = (int)LayoutRes_Get(0x26, 1);
    Mob_MoveRootParts((Script *)layoutId, (const Vec3A *)position);
    resource = (void *)LayoutRes_Get(0x26, 1);
    Mob_SetFrame((Script *)resource, 0x14);
    resource = (void *)LayoutRes_Get(0x26, 1);
    Mob_SetPriority((Script *)resource, 0xf);
    resource = (void *)0x0;
    memory = Mem_New(0x54);
    if (memory != (void *)0x0) {
        LoadScreen_Ctor((LoadScreen *)memory);
        resource = memory;
    }
    g_LoadScreen = (LoadScreen *)resource;
    LoadScreen_AddTask((int)resource);
    layoutIdForMob = (unsigned int)LayoutRes_Get(0x26, 1);
    mob = (LoadingMob *)Mob_CreateOrFail(1, (Script *)layoutIdForMob, -1, 0, 0);
    g_LoadScreen->mob = mob;
    *((LoadingMob *)g_LoadScreen->mob)->animation = 0x11;
    ((LoadingMob *)g_LoadScreen->mob)->flags |= 1;
    Mob_Play((Mob *)(int)((LoadingMob *)g_LoadScreen->mob), -1, 0, 0);
    LayoutMob_SetLayer((Mob *)((LoadingMob *)g_LoadScreen->mob), 4);
}
}
