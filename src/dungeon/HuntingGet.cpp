#include "game/addr.h"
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
extern int s_pack_hunting_get_pak;
extern int s_pack_hunting_title_pak;
}

struct T;

void HuntingGet_Open(int item)
{
    if (!g_HuntingGet) {
        struct T *memory = (struct T *)Mem_New(0x5C);
        if (memory) {
            HuntingGet_Ctor((HuntingGet *)memory, item);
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

HuntingGet *HuntingGet_Ctor(HuntingGet *huntingGet, int state)
{
    Task_Ctor((Task *)huntingGet, 0);
    huntingGet->vtable = HuntingGet_vtable;
    huntingGet->flags = 0;
    huntingGet->state = state;
    huntingGet->mob = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)huntingGet);
    HuntingGet_RequestPack(huntingGet);
    g_HuntingGet = huntingGet;
    return huntingGet;
}

void HuntingGet_Dtor(HuntingGet *huntingGet, int flags)
{
    if (huntingGet) {
        huntingGet->vtable = HuntingGet_vtable;
        HuntingGet_Unload(huntingGet);
        g_HuntingGet = 0;
        Task_Dtor((Task *)huntingGet, 0);
        if (flags & 1)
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
    LayoutRes_Unload(0x4C);
    TexBank_Free(0x101);
    ResTable_Remove(0x23);
    if (huntingGet->mob)
        Mob_Delete(huntingGet->mob);
    switch (huntingGet->state) {
    case 0:
    case 1:
        Pak_Release((Addr)&s_pack_hunting_get_pak);
        break;
    case 2:
    case 3:
        Pak_Release((Addr)&s_pack_hunting_title_pak);
        break;
    }
}

static inline void Se(int id, char v = 0)
{
    Sound_PlaySeIndex(g_Sound, id, v, 0, 0x7F, 0x40);
}

void HuntingGet_PlaySe(HuntingGet *huntingGet)
{
    switch (huntingGet->state) {
    case 0:
        if (huntingGet->mob->time == 0x1B00)
            Se(0x4D);
        break;
    case 1:
        if (huntingGet->mob->time == 0x1E00)
            Se(0x22);
        break;
    }
}

void HuntingGet_Draw(HuntingGet *huntingGet)
{
    if (huntingGet->phase == 10)
        Mob_Draw(huntingGet->mob->layout, 0.0f, 0.0f, 0);
}

inline bool IsCirclePressed()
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
            Mob_Play(huntingGet->mob, -1, HuntingGet_GetMotion(huntingGet, 0), 0);
            huntingGet->step = 11;
            break;
        case 11:
            if (huntingGet->mob->flags & MOB_ENDED)
                huntingGet->step = 12;
            break;
        case 12: {
            bool closes = false;
            if (IsCirclePressed() && !(huntingGet->flags & 1))
                closes = true;
            if (g_HuntingGet->flags & 2)
                closes = true;
            if (closes) {
                Mob_Play(huntingGet->mob, -1, HuntingGet_GetMotion(huntingGet, 1), 0);
                huntingGet->step = 13;
            }
            break;
        }
        case 13:
            if (huntingGet->mob->flags & MOB_ENDED) {
                huntingGet->done = 1;
                huntingGet->phase = 20;
                return;
            }
            break;
        }
        Mob_Update(huntingGet->mob);
        Mob_UpdateParts((MobLayout *)(((Mob *)huntingGet->mob)->layout), 0, 0, 0);
        if (huntingGet->step == 11)
            HuntingGet_PlaySe(huntingGet);
        break;
    }
}

int HuntingGet_GetMotion(HuntingGet *huntingGet, int isClosing)
{
    switch (huntingGet->state) {
    case 0:
        switch (isClosing) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 1:
        switch (isClosing) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    case 2:
        switch (isClosing) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 3:
        switch (isClosing) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    }
    return 0;
}
