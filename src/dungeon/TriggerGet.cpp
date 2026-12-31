#include "game/addr.h"
#include "game/trigger_get.h"
#include "game/day_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pad.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/trigger_get_globals.h"

void TriggerGet_Open(void)
{
    if (g_TriggerGet != 0) {
        return;
    }
    Addr memory = (Addr)Mem_New(0x54);
    if (memory == 0) {
        return;
    }
    TriggerGet_Ctor((TriggerGet *)memory);
}

int TriggerGet_IsOpen(void)
{
    return g_TriggerGet != 0;
}

TriggerGet *TriggerGet_Ctor(TriggerGet *triggerGet)
{
    Task_Ctor((Task *)triggerGet, 0);
    triggerGet->vtable = TriggerGet_vtable;
    triggerGet->mob = 0;
    Task_AddChild(g_RootTask, (Task *)triggerGet);
    TriggerGet_RequestPack(triggerGet);
    g_TriggerGet = triggerGet;
    return triggerGet;
}

void TriggerGet_Dtor(TriggerGet *triggerGet, int flags)
{
    if (triggerGet) {
        triggerGet->vtable = TriggerGet_vtable;
        TriggerGet_ReleasePack(triggerGet);
        g_TriggerGet = 0;
        Task_Dtor((Task *)triggerGet, 0);
        if (flags & 1)
            Mem_Free(triggerGet);
    }
}

void TriggerGet_RequestPack(TriggerGet *triggerGet)
{
    triggerGet->state = 0;
    triggerGet->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request("pack/triggerget", 0, -1, 0, 0);
}

void TriggerGet_LoadAssets(TriggerGet *triggerGet)
{
    float center[4];
    int part;
    center[0] = 240.0f;
    center[1] = 136.0f;
    center[2] = 0.0f;
    TexBank_Load("interface/triggerget/trigger_00.txb", 0x108, 0);
    LayoutRes_Load("interface/triggerget/trigger_get_all.dat", 0x47, (int)1);
    ResTable_Add("interface/triggerget/0000.mob", 0x1F);
    Mob_MoveRootParts(LayoutRes_Get(0x47, 1), (const Vec3A *)center);
    Mob_SetFrame(LayoutRes_Get(0x47, 1), 0x108);
    Mob_SetPriority(LayoutRes_Get(0x47, 1), 0xB);
    triggerGet->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x47, 1), -1, 0, 0);
    *triggerGet->mob->packs = 0x1F;
    part = Mob_FindPart(triggerGet->mob->layout, "shar_32x32_00");
    if (part != -1) {
        Mob_SetPartFrame(triggerGet->mob->layout, part, 0x134);
        Mob_SetPartImage(triggerGet->mob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(triggerGet->mob->layout, "shar_32x32_01");
    if (part != -1) {
        Mob_SetPartFrame(triggerGet->mob->layout, part, 0x134);
        Mob_SetPartImage(triggerGet->mob->layout, part, 0, 0x134000C);
    }
}

void TriggerGet_ReleasePack(TriggerGet *triggerGet)
{
    LayoutRes_Unload(0x47);
    TexBank_Free(0x108);
    ResTable_Remove(0x1F);
    if (!(((Addr)triggerGet->mob) == 0)) {
        Mob_Delete(triggerGet->mob);
    }
    Pak_Release((Addr)("pack/triggerget.pak"));
}

void TriggerGet_PlaySe(TriggerGet *triggerGet)
{
    int se = -1;
    if (triggerGet->mob->time == 0xE00) {
        switch (Day_GetRound()) {
        case 1:
            se = 125;
            break;
        case 2:
            se = 127;
            break;
        case 3:
            se = 129;
            break;
        case 4:
            se = 131;
            break;
        case 5:
            se = 133;
            break;
        case 6:
            se = 135;
            break;
        case 7:
            se = 137;
            break;
        }
        if (se != -1) {
            int restart = 0;
            Sound_PlaySeIndex(g_Sound, se, restart, 0, 0x7F, 0x40);
        }
    }
}

void TriggerGet_Draw(TriggerGet *triggerGet)
{
    if (triggerGet->state == 10)
        Mob_Draw(triggerGet->mob->layout, 0.0f, 0.0f, 0);
}

inline bool IsCirclePressed()
{
    return g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED;
}

void TriggerGet_Update(TriggerGet *triggerGet)
{
    switch (triggerGet->state) {
    case 0:
        if (Pak_PendingCount())
            return;
        TriggerGet_LoadAssets(triggerGet);
        triggerGet->state = 10;
    case 10:
        switch (triggerGet->step) {
        case 10:
            Mob_Play(triggerGet->mob, -1, 0, 0);
            triggerGet->step = 11;
            break;
        case 11:
            if (triggerGet->mob->flags & MOB_ENDED)
                triggerGet->step = 12;
            break;
        case 12:
            if (IsCirclePressed()) {
                Mob_Play(triggerGet->mob, -1, 1, 0);
                triggerGet->step = 13;
            }
            break;
        case 13:
            if (triggerGet->mob->flags & MOB_ENDED) {
                triggerGet->done = 1;
                triggerGet->state = 20;
                return;
            }
            break;
        }
        Mob_Update(triggerGet->mob);
        Mob_UpdateParts((MobLayout *)(triggerGet->mob->layout), 0, 0, 0);
        if (triggerGet->step == 11)
            TriggerGet_PlaySe(triggerGet);
        break;
    }
}
