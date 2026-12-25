#include "game/trigger_use.h"
#include "game/game_flags.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/trigger_use_globals.h"

extern "C" {
extern char D_089BC270[1];
extern char D_089BC280[1];
extern char D_089BC2A8[1];
extern char D_089BC2D0[1];
extern char D_089BC2F0[1];
extern char D_089BC300[1];
extern char D_089BC310[];
}

void TriggerUse_Open(void)
{
    if (g_TriggerUse != 0) {
        return;
    }
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    TriggerUse_Ctor((void *)r0);
    return;
}

int TriggerUse_IsOpen(void)
{
    return g_TriggerUse != 0;
}

void *TriggerUse_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&TriggerUse_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    TriggerUse_RequestPack((TriggerUse *)arg0);
    g_TriggerUse = (TriggerUse *)arg0;
    g_GameState.flags = (int)(g_GameState.flags | 0x100000);
    return arg0;
}

void TriggerUse_Dtor(TriggerUse *triggerUse, int f)
{
    if (triggerUse) {
        triggerUse->vtable = TriggerUse_vtable;
        TriggerUse_ReleasePack(triggerUse);
        g_TriggerUse = 0;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        Task_Dtor((Task *)triggerUse, 0);
        if (f & 1)
            Mem_Free(triggerUse);
    }
}

void TriggerUse_RequestPack(TriggerUse *triggerUse)
{
    triggerUse->state = 0;
    triggerUse->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BC270, 0, -1, 0, 0);
}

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

void TriggerUse_ReleasePack(TriggerUse *triggerUse)
{
    Sound_StopStream((Sound *)g_Sound);
    LayoutRes_Unload(0x48);
    TexBank_Free(0x107);
    ResTable_Remove(0x20);
    Sound_FreeBank((Sound *)g_Sound, 0xD4);
    if (!(((int)triggerUse->mob) == 0)) {
        Mob_Delete((Mob *)triggerUse->mob);
    }
    Pak_Release((int)(&D_089BC310));
}

void TriggerUse_Update(TriggerUse *triggerUse)
{
    switch (triggerUse->state) {
    case 0:
        if (Pak_PendingCount() != 0)
            break;
        TriggerUse_LoadAssets(triggerUse);
        triggerUse->state = 10;
    case 10:
        switch (triggerUse->step) {
        case 10:
            Mob_Play(((Mob *)triggerUse->mob), -1, 0, 0);
            triggerUse->step = 11;
            break;
        case 11:
            if (((Mob *)triggerUse->mob)->flags & 2) {
                triggerUse->done = 1;
                triggerUse->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)triggerUse->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)triggerUse->mob)->layout), 0, 0, 0);
        TriggerUse_PlaySe(triggerUse);
        break;
    }
}

void TriggerUse_Draw(TriggerUse *triggerUse)
{
    if (triggerUse->state == 10)
        Mob_Draw(((struct Mob *)triggerUse->mob)->layout, 0.0f, 0.0f, 0);
}

void TriggerUse_PlaySe(TriggerUse *triggerUse)
{
    if (((int *)triggerUse->mob)[8] == 0x1000) {
        int a = 0;
        Sound_PlaySeIndex((Sound *)g_Sound, 0x1FA, a, 0, 0x7F, 0x40);
    }
}
