#include "game/addr.h"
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

void TriggerUse_Open(void)
{
    if (g_TriggerUse != 0) {
        return;
    }
    Addr memory = (Addr)Mem_New(0x54);
    if (memory == 0) {
        return;
    }
    TriggerUse_Ctor((TriggerUse *)memory);
}

int TriggerUse_IsOpen(void)
{
    return g_TriggerUse != 0;
}

TriggerUse *TriggerUse_Ctor(TriggerUse *triggerUse)
{
    Task_Ctor((Task *)triggerUse, 0);
    triggerUse->vtable = TriggerUse_vtable;
    triggerUse->mob = 0;
    Task_AddChild(g_RootTask, (Task *)triggerUse);
    TriggerUse_RequestPack(triggerUse);
    g_TriggerUse = triggerUse;
    g_GameState.flags |= GAME_SCREEN_OPEN;
    return triggerUse;
}

void TriggerUse_Dtor(TriggerUse *triggerUse, int flags)
{
    if (triggerUse) {
        triggerUse->vtable = TriggerUse_vtable;
        TriggerUse_ReleasePack(triggerUse);
        g_TriggerUse = 0;
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        Task_Dtor((Task *)triggerUse, 0);
        if (flags & 1)
            Mem_Free(triggerUse);
    }
}

void TriggerUse_RequestPack(TriggerUse *triggerUse)
{
    triggerUse->state = 0;
    triggerUse->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request("pack/triggeruse", 0, -1, 0, 0);
}

void TriggerUse_LoadAssets(TriggerUse *triggerUse)
{
    float center[4];
    int part;
    center[0] = 240.0f;
    center[1] = 136.0f;
    center[2] = 0.0f;
    TexBank_Load("interface/triggeruse/trigger_use.txb", 0x107, 0);
    LayoutRes_Load("interface/triggeruse/trigger_all_00.dat", 0x48, (int)1);
    ResTable_Add("interface/triggeruse/0000.mob", 0x20);
    Sound_LoadBank(g_Sound, 0xD4);
    Mob_MoveRootParts(LayoutRes_Get(0x48, 1), (const Vec3A *)center);
    Mob_SetFrame(LayoutRes_Get(0x48, 1), 0x107);
    Mob_SetPriority(LayoutRes_Get(0x48, 1), 0xB);
    triggerUse->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x48, 1), -1, 0, 0);
    *triggerUse->mob->packs = 0x20;
    part = Mob_FindPart(triggerUse->mob->layout, "shar_32x32_00");
    if (part != -1) {
        Mob_SetPartFrame(triggerUse->mob->layout, part, 0x134);
        Mob_SetPartImage(triggerUse->mob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(triggerUse->mob->layout, "shar_32x32_01");
    if (part != -1) {
        Mob_SetPartFrame(triggerUse->mob->layout, part, 0x134);
        Mob_SetPartImage(triggerUse->mob->layout, part, 0, 0x134000C);
    }
}

void TriggerUse_ReleasePack(TriggerUse *triggerUse)
{
    Sound_StopEffects(g_Sound);
    LayoutRes_Unload(0x48);
    TexBank_Free(0x107);
    ResTable_Remove(0x20);
    Sound_FreeBank(g_Sound, 0xD4);
    if (!(((Addr)triggerUse->mob) == 0)) {
        Mob_Delete(triggerUse->mob);
    }
    Pak_Release((Addr)("pack/triggeruse.pak"));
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
            Mob_Play(triggerUse->mob, -1, 0, 0);
            triggerUse->step = 11;
            break;
        case 11:
            if (triggerUse->mob->flags & MOB_ENDED) {
                triggerUse->done = 1;
                triggerUse->state = 20;
                return;
            }
            break;
        }
        Mob_Update(triggerUse->mob);
        Mob_UpdateParts((MobLayout *)(triggerUse->mob->layout), 0, 0, 0);
        TriggerUse_PlaySe(triggerUse);
        break;
    }
}

void TriggerUse_Draw(TriggerUse *triggerUse)
{
    if (triggerUse->state == 10)
        Mob_Draw(triggerUse->mob->layout, 0.0f, 0.0f, 0);
}

void TriggerUse_PlaySe(TriggerUse *triggerUse)
{
    if (((int *)triggerUse->mob)[8] == 0x1000) {
        int isCommon = 0;
        Sound_PlaySeIndex(g_Sound, 0x1FA, isCommon, 0, 0x7F, 0x40);
    }
}
