#include "game/load_screen.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/load_screen_globals.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char s_interface_cmn_i_load_txb[1], s_interface_cmn_i_load_dat[1], s_interface_cmn_i_load_mob[1];
}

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

void LoadScreen_SetMode(int param_1)
{
    if ((*(int *)&g_LoadScreen) != 0) {
        if (!(param_1 == 0)) {
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) =
                (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) | 1;
            if (param_1 == 2) {
                *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) =
                    (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) | 2;
            }
        } else {
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) =
                (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) & 0xfffffffd;
            if (param_1) {
            }
            *((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c)) =
                (*((unsigned int *)((*(int *)&g_LoadScreen) + 0x4c))) & 0xfffffffe;
        }
        *((unsigned int *)((*(int *)&g_LoadScreen) + 0x50)) = 0;
    }
    return;
}

void *LoadScreen_Ctor(LoadScreen *screen)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = &LoadScreen_vtable;
    screen->flags = 0;
    screen->ticks = 0;
    return screen;
}

void LoadScreen_Dtor(LoadScreen *screen, int f)
{
    if (screen) {
        screen->vtable = LoadScreen_vtable;
        Task_Dtor((Task *)screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}

void LoadScreen_AddTask(int p0)
{
    Task_AddChild((Task *)g_RootTask, (Task *)p0);
    Task_SetPriority((Task *)p0, 7);
}

typedef struct Entry {
    int f0;
    void *ptr;
} Entry;

void LoadScreen_Update(LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        int ticks;
        if (!Pak_PendingCount())
            return;
        ticks = ++screen->ticks;
        screen->ticks = ticks <= 150 ? ticks : 150;
        if (!(screen->flags & 1) && screen->ticks < 150)
            return;
    }
    Mob_Update((Mob *)((Entry *)screen->mob));
    Mob_UpdateParts((MobLayout *)(((Entry *)screen->mob)->ptr), 0, 0, 0);
}

struct H {
    int a;
    int mob;
};

void LoadScreen_Draw(LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        if (!Pak_PendingCount())
            return;
        if (!(screen->flags & 1) && screen->ticks < 150)
            return;
    }
    Mob_Draw((Script *)(((struct H *)screen->mob)->mob), 0.0f, 0.0f, 0);
}
