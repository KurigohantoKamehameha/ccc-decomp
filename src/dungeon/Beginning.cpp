#include "game/addr.h"
#include "game/beginning.h"
#include "game/beginning_funcs.h"
#include "game/beginning_globals.h"
#include "game/day_funcs.h"
#include "game/hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

void Beginning_Open(void)
{
    if (g_Beginning != 0) {
        return;
    }
    Addr memory = (Addr)Mem_New(0x54);
    if (memory == 0) {
        return;
    }
    Beginning_Ctor((Beginning *)memory);
}

int Beginning_IsOpen(void)
{
    return g_Beginning != 0;
}

Beginning *Beginning_Ctor(Beginning *beginning)
{
    Task_Ctor((Task *)beginning, 0);
    beginning->vtable = Beginning_vtable;
    beginning->mob = 0;
    Task_AddChild(g_RootTask, (Task *)beginning);
    Beginning_RequestPack(beginning);
    g_Beginning = beginning;
    return beginning;
}

void Beginning_Dtor(Beginning *beginning, int flags)
{
    if (beginning) {
        beginning->vtable = Beginning_vtable;
        Beginning_ReleasePack(beginning);
        g_Beginning = 0;
        Task_Dtor((Task *)beginning, 0);
        if (flags & 1)
            Mem_Free(beginning);
    }
}

void Beginning_RequestPack(Beginning *beginning)
{
    beginning->state = 0;
    beginning->step = 0xA;
    LoadScreen_SetMode(1);
    Pak_Request("pack/beginning", 0, -1, 0, 0);
}

void Beginning_LoadAssets(Beginning *beginning)
{
    float center[4];
    int part;
    center[0] = 240.0f;
    center[1] = 136.0f;
    center[2] = 0.0f;
    TexBank_Load("interface/beginning/0000.txb", 0x10B, 0);
    LayoutRes_Load("interface/beginning/beg_all.dat", 0x45, (int)1);
    ResTable_Add("interface/beginning/0000.mob", 0x1D);
    Mob_MoveRootParts(LayoutRes_Get(0x45, 1), (const Vec3A *)center);
    Mob_SetFrame(LayoutRes_Get(0x45, 1), 0x10B);
    Mob_SetPriority(LayoutRes_Get(0x45, 1), 0xB);
    Sound_LoadBank(g_Sound, 0x91);
    Sound_LoadBank(g_Sound, 0xA9);
    beginning->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x45, 1), -1, 0, 0);
    *beginning->mob->packs = 0x1D;
    Hud_SetRemainingDigits(beginning, Beginning_GetRemainingCount(beginning, Day_GetRound() - 1));
    part = Mob_FindPart(beginning->mob->layout, "before_tex");
    if (part != -1)
        Mob_SetPartImage(beginning->mob->layout, part, 0, Beginning_GetRoundImage(beginning, Day_GetRound() - 1));
    part = Mob_FindPart(beginning->mob->layout, "after_tex");
    if (part != -1)
        Mob_SetPartImage(beginning->mob->layout, part, 0, Beginning_GetRoundImage(beginning, Day_GetRound()));
}

void Beginning_ReleasePack(Beginning *beginning)
{
    LayoutRes_Unload(0x45);
    TexBank_Free(0x10B);
    ResTable_Remove(0x1D);
    Sound_FreeBank(g_Sound, 0x91);
    Sound_FreeBank(g_Sound, 0xA9);
    if (beginning->mob)
        Mob_Delete(beginning->mob);
    Pak_Release((Addr) "pack/beginning.pak");
}

void Beginning_Draw(Beginning *beginning)
{
    if (beginning->state == 10)
        Mob_Draw(beginning->mob->layout, 0.0f, 0.0f, 0);
}

typedef struct T {
    int pad[3];
    int v[8];
} T;

int Beginning_GetRoundImage(Beginning *self, int round)
{
    T images;
    int isNegative, index;
    images.v[0] = 0x10B0001;
    images.v[1] = 0x10B0002;
    images.v[2] = 0x10B0003;
    images.v[3] = 0x10B0004;
    images.v[4] = 0x10B0005;
    images.v[5] = 0x10B0006;
    images.v[6] = 0x10B0007;
    images.v[7] = 0x10B0008;
    isNegative = round < 0;
    index = 0;
    if (!isNegative) {
        index = round;
        if ((7 < index) != 0)
            index = 7;
    }
    return images.v[index];
}

typedef struct GetRemainingCountView {
    int pad[3];
    int v[9];
} GetRemainingCountView;

int Beginning_GetRemainingCount(Beginning *self, int round)
{
    GetRemainingCountView counts;
    int isNegative, index;
    counts.v[0] = 999;
    counts.v[1] = 0x80;
    counts.v[2] = 0x40;
    counts.v[3] = 0x20;
    counts.v[4] = 0x10;
    counts.v[5] = 8;
    counts.v[6] = 4;
    counts.v[7] = 2;
    counts.v[8] = 1;
    isNegative = round < 0;
    index = 0;
    if (!isNegative) {
        index = round;
        if ((7 < index) != 0)
            index = 7;
    }
    return counts.v[index];
}

static inline void PlaySeB(int id, bool isCommon)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon ? 1 : 0, 0, 0x7F, 0x40);
}

void Beginning_Update(Beginning *beginning)
{
    switch (beginning->state) {
    case 0:
        if (Pak_PendingCount() != 0) {
            return;
        }
        Beginning_LoadAssets(beginning);
        beginning->state = 10;
    case 10:
        switch (beginning->step) {
        case 10: {
            int s1 = 0;
            switch (Day_GetRound()) {
            case 1:
                s1 = 0;
                break;
            case 2:
                s1 = 1;
                break;
            case 3:
                s1 = 2;
                break;
            case 4:
                s1 = 3;
                break;
            case 5:
                s1 = 4;
                break;
            case 6:
                s1 = 5;
                break;
            case 7:
                s1 = 6;
                break;
            }
            Mob_Play(beginning->mob, -1, s1, 0);
            PlaySeB(0x1CF, false);
            beginning->step = 11;
            break;
        }
        case 11:
            if (beginning->mob->flags & MOB_ENDED) {
                Mob_Play(beginning->mob, -1, 7, 0);
                beginning->step = 12;
            }
            break;
        case 12:
            if (beginning->mob->flags & MOB_ENDED) {
                Mob_Play(beginning->mob, -1, 9, 0);
                beginning->step = 13;
                PlaySeB(0x1BA, false);
            }
            break;
        case 13: {
            int s1 = Mob_GetLength(beginning->mob);
            if (s1 != 0) {
                int frame = beginning->mob->time / 256;
                int remainingCount = Beginning_GetRemainingCount(beginning, Day_GetRound() - 1);
                int lost = Beginning_GetRemainingCount(beginning, Day_GetRound()) - remainingCount;
                Hud_SetRemainingDigits(
                    beginning, (int)((float)remainingCount + ((float)lost / (float)s1) * (float)frame));
            }
            if (beginning->mob->flags & MOB_ENDED) {
                Mob_Play(beginning->mob, -1, 8, 0);
                beginning->step = 14;
            }
            break;
        }
        case 14:
            if (beginning->mob->flags & MOB_ENDED) {
                beginning->done = 1;
                beginning->state = 20;
                return;
            }
            break;
        }
        Mob_Update(beginning->mob);
        Mob_UpdateParts((MobLayout *)(beginning->mob->layout), 0, 0, 0);
        break;
    }
}
