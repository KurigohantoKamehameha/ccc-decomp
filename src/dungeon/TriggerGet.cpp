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

extern "C" {
extern char D_089BC198[1];
extern char D_089BC1A8[1];
extern char D_089BC1CC[1];
extern char D_089BC1F8[1];
extern char D_089BC218[1];
extern char D_089BC228[1];
extern char D_089BC238[];
}

void TriggerGet_Open(void)
{
    if (g_TriggerGet != 0) {
        return;
    }
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    TriggerGet_Ctor((void *)r0);
    return;
}

int TriggerGet_IsOpen(void)
{
    return g_TriggerGet != 0;
}

void *TriggerGet_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&TriggerGet_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    TriggerGet_RequestPack((TriggerGet *)arg0);
    g_TriggerGet = (TriggerGet *)arg0;
    return arg0;
}

void TriggerGet_Dtor(TriggerGet *triggerGet, int f)
{
    if (triggerGet) {
        triggerGet->vtable = TriggerGet_vtable;
        TriggerGet_ReleasePack(triggerGet);
        g_TriggerGet = 0;
        Task_Dtor((Task *)triggerGet, 0);
        if (f & 1)
            Mem_Free(triggerGet);
    }
}

void TriggerGet_RequestPack(TriggerGet *triggerGet)
{
    triggerGet->state = 0;
    triggerGet->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BC198, 0, -1, 0, 0);
}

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

void TriggerGet_ReleasePack(TriggerGet *triggerGet)
{
    LayoutRes_Unload(0x47);
    TexBank_Free(0x108);
    ResTable_Remove(0x1F);
    if (!(((int)triggerGet->mob) == 0)) {
        Mob_Delete((Mob *)triggerGet->mob);
    }
    Pak_Release((int)(&D_089BC238));
}

void TriggerGet_PlaySe(TriggerGet *triggerGet)
{
    int param_1 = (int)triggerGet;
    unsigned int uVar1;
    int iVar2;
    iVar2 = -1;
    if ((*((int *)((*((int *)(param_1 + 0x48))) + 0x20))) == 0xe00) {
        uVar1 = Day_GetRound();
        switch (uVar1) {
        case 1:
            iVar2 = 0x7d;
            break;

        case 2:
            iVar2 = 0x7f;
            break;

            if (0) {
            }
        case 3:
            iVar2 = 0x81;
            break;

        case 4:
            iVar2 = 0x83;
            break;

        case 5:
            iVar2 = 0x85;
            break;

        case 6:
            iVar2 = 0x87;
            break;

        case 7:
            iVar2 = 0x89;
        }

        if (iVar2 != (-1)) {
            Sound_PlaySeIndex((Sound *)g_Sound, iVar2, uVar1 = '\0', 0, 0x7f, 0x40);
        }
    }
    return;
}

void TriggerGet_Draw(TriggerGet *triggerGet)
{
    if (triggerGet->state == 10)
        Mob_Draw(((struct Mob *)triggerGet->mob)->layout, 0.0f, 0.0f, 0);
}

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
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
            Mob_Play(((Mob *)triggerGet->mob), -1, 0, 0);
            triggerGet->step = 11;
            break;
        case 11:
            if (((Mob *)triggerGet->mob)->flags & 2)
                triggerGet->step = 12;
            break;
        case 12:
            if (Idle()) {
                Mob_Play(((Mob *)triggerGet->mob), -1, 1, 0);
                triggerGet->step = 13;
            }
            break;
        case 13:
            if (((Mob *)triggerGet->mob)->flags & 2) {
                triggerGet->done = 1;
                triggerGet->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)triggerGet->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)triggerGet->mob)->layout), 0, 0, 0);
        if (triggerGet->step == 11)
            TriggerGet_PlaySe(triggerGet);
        break;
    }
}
