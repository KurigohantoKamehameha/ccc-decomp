#include "game/funcs.h"
#include "game/protos.h"
#include "game/load_screen.h"
extern char s_interface_cmn_i_load_txb[1];
extern char s_interface_cmn_i_load_dat[1];
extern char s_interface_cmn_i_load_mob[1];
typedef struct {
    unsigned int flags;
    char pad04[0x18];
    unsigned int *animation;
} LoadingMob;



extern LoadScreen *g_LoadScreen;
extern int LoadScreen_Ctor();
extern int LoadScreen_AddTask();
extern int LayoutMob_SetLayer();
extern int Mob_SetPriority();
extern int Mob_MoveRootParts();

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
    layoutId = LayoutRes_Get(0x26, 1);
    Mob_MoveRootParts(layoutId, position);
    resource = (void *)LayoutRes_Get(0x26, 1);
    Mob_SetFrame(resource, 0x14);
    resource = (void *)LayoutRes_Get(0x26, 1);
    Mob_SetPriority(resource, 0xf);
    resource = (void *)0x0;
    memory = Mem_New(0x54);
    if (memory != (void *)0x0) {
        LoadScreen_Ctor(memory);
        resource = memory;
    }
    g_LoadScreen = resource;
    LoadScreen_AddTask((int)resource);
    layoutIdForMob = LayoutRes_Get(0x26, 1);
    mob = Mob_CreateOrFail(1, layoutIdForMob, -1, 0, 0);
    g_LoadScreen->f48 = mob;
    *((LoadingMob *)g_LoadScreen->f48)->animation = 0x11;
    ((LoadingMob *)g_LoadScreen->f48)->flags |= 1;
    Mob_Play(((LoadingMob *)g_LoadScreen->f48), -1, 0, 0);
    LayoutMob_SetLayer(((LoadingMob *)g_LoadScreen->f48), 4);
}
