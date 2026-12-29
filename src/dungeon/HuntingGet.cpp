#include "game/hunting_get.h"
#include "game/hunting_funcs.h"
#include "game/hunting_get_funcs.h"
#include "game/hunting_get_globals.h"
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

extern "C" {
extern int D_089BC058;
extern int D_089BC070;
}

struct T;

void HuntingGet_Open(int a)
{
    if (!g_HuntingGet) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            HuntingGet_Ctor(p, a);
        }
    }
}

int HuntingGet_IsOpen(void)
{
    return g_HuntingGet != 0;
}

int HuntingGet_IsWaiting(void)
{
    if (g_HuntingGet == 0) {
        return 0x1;
    }
    if (g_HuntingGet->phase != 0xA) {
        return 0;
    }
    return 0x1;
}

void HuntingGet_SetFlag2(void)
{
    if (g_HuntingGet == 0) {
        return;
    }
    g_HuntingGet->flags = (g_HuntingGet->flags | 0x2);
}

void *HuntingGet_Ctor(void *arg0, int arg1)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&HuntingGet_vtable;
    (*(int *)((char *)arg0 + 0x4C)) = 0;
    (*(int *)((char *)arg0 + 0x50)) = arg1;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    HuntingGet_RequestPack((HuntingGet *)arg0);
    g_HuntingGet = (HuntingGet *)arg0;
    return arg0;
}

void HuntingGet_Dtor(HuntingGet *huntingGet, int f)
{
    if (huntingGet) {
        huntingGet->vtable = HuntingGet_vtable;
        HuntingGet_Unload(huntingGet);
        g_HuntingGet = 0;
        Task_Dtor((Task *)huntingGet, 0);
        if (f & 1)
            Mem_Free(huntingGet);
    }
}

void HuntingGet_RequestPack(HuntingGet *huntingGet)
{
    huntingGet->phase = 0;
    huntingGet->step = 10;
    LoadScreen_SetMode(0);
    if (huntingGet->state < 2) {
        if (huntingGet->state >= 0)
            Pak_Request("pack/hunting_get", 0, -1, 0, 0);
    } else if (huntingGet->state < 4)
        Pak_Request("pack/hunting_title", 0, -1, 0, 0);
}

void HuntingGet_Unload(HuntingGet *huntingGet)
{
    int temp_a0;
    int temp_s0;

    LayoutRes_Unload(0x4C);
    TexBank_Free(0x101);
    ResTable_Remove(0x23);
    temp_a0 = (*(int *)((char *)huntingGet + 0x48));
    if (temp_a0 != 0) {
        Mob_Delete((Mob *)temp_a0);
    }
    temp_s0 = (*(int *)((char *)huntingGet + 0x50));
    if (temp_s0 < 2) {
        if (temp_s0 >= 0) {
            Pak_Release((int)(&D_089BC058));
        }
    } else if (temp_s0 < 4) {
        Pak_Release((int)(&D_089BC070));
    }
}

static inline void Se(int id, char v = 0)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, v, 0, 0x7F, 0x40);
}

void HuntingGet_PlaySe(HuntingGet *huntingGet)
{
    switch (huntingGet->state) {
    case 0:
        if (((Mob *)huntingGet->mob)->time == 0x1B00)
            Se(0x4D);
        break;
    case 1:
        if (((Mob *)huntingGet->mob)->time == 0x1E00)
            Se(0x22);
        break;
    }
}

void HuntingGet_Draw(HuntingGet *huntingGet)
{
    if (huntingGet->phase == 10)
        Mob_Draw(((struct Mob *)huntingGet->mob)->layout, 0.0f, 0.0f, 0);
}

inline bool Idle()
{
    return g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED;
}

void HuntingGet_Update(HuntingGet *huntingGet)
{
    switch (huntingGet->phase) {
    case 0:
        if (Pak_PendingCount())
            return;
        Hunting_LoadAssets2(huntingGet);
        huntingGet->phase = 10;
    case 10:
        switch (huntingGet->step) {
        case 10:
            Mob_Play(((Mob *)huntingGet->mob), -1, HuntingGet_GetMotion(huntingGet, 0), 0);
            huntingGet->step = 11;
            break;
        case 11:
            if (((Mob *)huntingGet->mob)->flags & 2)
                huntingGet->step = 12;
            break;
        case 12: {
            bool go = false;
            if (Idle() && !(huntingGet->flags & 1))
                go = true;
            if (g_HuntingGet->flags & 2)
                go = true;
            if (go) {
                Mob_Play(((Mob *)huntingGet->mob), -1, HuntingGet_GetMotion(huntingGet, 1), 0);
                huntingGet->step = 13;
            }
            break;
        }
        case 13:
            if (((Mob *)huntingGet->mob)->flags & 2) {
                huntingGet->done = 1;
                huntingGet->phase = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)huntingGet->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)huntingGet->mob)->layout), 0, 0, 0);
        if (huntingGet->step == 11)
            HuntingGet_PlaySe(huntingGet);
        break;
    }
}

int HuntingGet_GetMotion(HuntingGet *huntingGet, int k)
{
    switch (huntingGet->state) {
    case 0:
        switch (k) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 1:
        switch (k) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    case 2:
        switch (k) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 3:
        switch (k) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    }
    return 0;
}
