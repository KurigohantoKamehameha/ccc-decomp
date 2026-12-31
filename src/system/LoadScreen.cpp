#include "game/addr.h"
#include "game/unsized.h"
#include "game/load_screen.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/load_screen_globals.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern char s_interface_cmn_i_load_txb[UNSIZED], s_interface_cmn_i_load_dat[UNSIZED],
    s_interface_cmn_i_load_mob[UNSIZED];
}

void LoadScreen_LoadAssets(void)
{
    Addr layoutId;
    void *resource;
    void *memory;
    UAddr layoutIdForMob;
    Mob *mob;
    float position[4];

    position[0] = 240.0;
    position[1] = 136.0;
    position[2] = 0.0;
    TexBank_Load(s_interface_cmn_i_load_txb, 0x14, 0);
    LayoutRes_Load(s_interface_cmn_i_load_dat, 0x26, (int)0x1);
    ResTable_Add(s_interface_cmn_i_load_mob, 0x11);
    layoutId = (Addr)LayoutRes_Get(0x26, 1);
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
    LoadScreen_AddTask((Addr)resource);
    layoutIdForMob = (UAddr)LayoutRes_Get(0x26, 1);
    mob = Mob_CreateOrFail(1, (Script *)layoutIdForMob, -1, 0, 0);
    g_LoadScreen->mob = mob;
    *g_LoadScreen->mob->packs = 0x11;
    g_LoadScreen->mob->flags |= MOB_LOOPS;
    Mob_Play(g_LoadScreen->mob, -1, 0, 0);
    LayoutMob_SetLayer(g_LoadScreen->mob, 4);
}

void LoadScreen_SetMode(int mode)
{
    if (g_LoadScreen != 0) {
        if (mode != LOAD_SCREEN_DELAYED) {
            g_LoadScreen->flags |= LOAD_SCREEN_NO_DELAY;
            if (mode == LOAD_SCREEN_ALWAYS) {
                g_LoadScreen->flags |= LOAD_SCREEN_FORCED;
            }
        } else {
            g_LoadScreen->flags &= ~LOAD_SCREEN_FORCED;
            if (mode) {
            }
            g_LoadScreen->flags &= ~LOAD_SCREEN_NO_DELAY;
        }
        g_LoadScreen->ticks = 0;
    }
}

void *LoadScreen_Ctor(LoadScreen *screen)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = &LoadScreen_vtable;
    screen->flags = 0;
    screen->ticks = 0;
    return screen;
}

void LoadScreen_Dtor(LoadScreen *screen, int flag)
{
    if (screen) {
        screen->vtable = LoadScreen_vtable;
        Task_Dtor((Task *)screen, 0);
        if (flag & 1)
            Mem_Free(screen);
    }
}

void LoadScreen_AddTask(Addr screen)
{
    Task_AddChild(g_RootTask, (Task *)screen);
    Task_SetPriority((Task *)screen, 7);
}

void LoadScreen_Update(LoadScreen *screen)
{
    if (!(screen->flags & LOAD_SCREEN_FORCED)) {
        int ticks;
        if (!Pak_PendingCount())
            return;
        ticks = ++screen->ticks;
        screen->ticks = ticks <= LOAD_SCREEN_DELAY ? ticks : LOAD_SCREEN_DELAY;
        if (!(screen->flags & LOAD_SCREEN_NO_DELAY) && screen->ticks < LOAD_SCREEN_DELAY)
            return;
    }
    Mob_Update(screen->mob);
    Mob_UpdateParts((MobLayout *)(screen->mob)->layout, 0, 0, 0);
}

void LoadScreen_Draw(LoadScreen *screen)
{
    if (!(screen->flags & LOAD_SCREEN_FORCED)) {
        if (!Pak_PendingCount())
            return;
        if (!(screen->flags & LOAD_SCREEN_NO_DELAY) && screen->ticks < LOAD_SCREEN_DELAY)
            return;
    }
#ifdef CCC_PORT
    WidePlace edge(LABEL_EDGE);
#endif
    Mob_Draw(screen->mob->layout, 0.0f, 0.0f, 0);
}
