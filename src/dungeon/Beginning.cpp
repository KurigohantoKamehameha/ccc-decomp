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
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    Beginning_Ctor((void *)r0);
}

int Beginning_IsOpen(void)
{
    return g_Beginning != 0;
}

void *Beginning_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&Beginning_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    Beginning_RequestPack((Beginning *)arg0);
    g_Beginning = (Beginning *)arg0;
    return arg0;
}

void Beginning_Dtor(Beginning *beginning, int f)
{
    if (beginning) {
        beginning->vtable = Beginning_vtable;
        Beginning_ReleasePack(beginning);
        g_Beginning = 0;
        Task_Dtor((Task *)beginning, 0);
        if (f & 1)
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
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load("interface/beginning/0000.txb", 0x10B, 0);
    LayoutRes_Load("interface/beginning/beg_all.dat", 0x45, (void *)1);
    ResTable_Add("interface/beginning/0000.mob", 0x1D);
    Mob_MoveRootParts(LayoutRes_Get(0x45, 1), (const Vec3A *)v);
    Mob_SetFrame(LayoutRes_Get(0x45, 1), 0x10B);
    Mob_SetPriority(LayoutRes_Get(0x45, 1), 0xB);
    Sound_LoadBank((Sound *)g_Sound, 0x91);
    Sound_LoadBank((Sound *)g_Sound, 0xA9);
    beginning->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x45, 1), -1, 0, 0);
    *((struct Mob *)beginning->mob)->packs = 0x1D;
    Hud_SetRemainingDigits(beginning, Beginning_GetRemainingCount(beginning, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)beginning->mob)->layout, "before_tex");
    if (k != -1)
        Mob_SetPartImage(
            ((struct Mob *)beginning->mob)->layout, k, 0, Beginning_GetRoundImage(beginning, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)beginning->mob)->layout, "after_tex");
    if (k != -1)
        Mob_SetPartImage(
            ((struct Mob *)beginning->mob)->layout, k, 0, Beginning_GetRoundImage(beginning, Day_GetRound()));
}

void Beginning_ReleasePack(Beginning *p0)
{
    LayoutRes_Unload(0x45);
    TexBank_Free(0x10B);
    ResTable_Remove(0x1D);
    Sound_FreeBank((Sound *)g_Sound, 0x91);
    Sound_FreeBank((Sound *)g_Sound, 0xA9);
    if (!(((int)p0->mob) == 0)) {
        Mob_Delete((Mob *)p0->mob);
    }
    Pak_Release((int)("pack/beginning.pak"));
}

void Beginning_Draw(Beginning *beginning)
{
    if (beginning->state == 10)
        Mob_Draw(((struct Mob *)beginning->mob)->layout, 0.0f, 0.0f, 0);
}

typedef struct T {
    int pad[3];
    int v[8];
} T;

int Beginning_GetRoundImage(Beginning *self, int i)
{
    T t;
    int neg, r;
    t.v[0] = 0x10B0001;
    t.v[1] = 0x10B0002;
    t.v[2] = 0x10B0003;
    t.v[3] = 0x10B0004;
    t.v[4] = 0x10B0005;
    t.v[5] = 0x10B0006;
    t.v[6] = 0x10B0007;
    t.v[7] = 0x10B0008;
    neg = i < 0;
    r = 0;
    if (!neg) {
        r = i;
        if ((7 < r) != 0)
            r = 7;
    }
    return t.v[r];
}

typedef struct GetRemainingCountView {
    int pad[3];
    int v[9];
} GetRemainingCountView;

int Beginning_GetRemainingCount(Beginning *self, int i)
{
    GetRemainingCountView t;
    int neg, r;
    t.v[0] = 999;
    t.v[1] = 0x80;
    t.v[2] = 0x40;
    t.v[3] = 0x20;
    t.v[4] = 0x10;
    t.v[5] = 8;
    t.v[6] = 4;
    t.v[7] = 2;
    t.v[8] = 1;
    neg = i < 0;
    r = 0;
    if (!neg) {
        r = i;
        if ((7 < r) != 0)
            r = 7;
    }
    return t.v[r];
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

void Beginning_Update(Beginning *a0)
{
    switch (a0->state) {
    case 0:
        if (Pak_PendingCount() != 0) {
            return;
        }
        Beginning_LoadAssets(a0);
        a0->state = 10;
    case 10:
        switch (a0->step) {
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
            Mob_Play(((Mob *)a0->mob), -1, s1, 0);
            PlaySeB(0x1CF, false);
            a0->step = 11;
            break;
        }
        case 11:
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 7, 0);
                a0->step = 12;
            }
            break;
        case 12:
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 9, 0);
                a0->step = 13;
                PlaySeB(0x1BA, false);
            }
            break;
        case 13: {
            int s1 = Mob_GetLength(((Mob *)a0->mob));
            if (s1 != 0) {
                int s2 = ((Mob *)a0->mob)->time / 256;
                int s3 = Beginning_GetRemainingCount(a0, Day_GetRound() - 1);
                int d = Beginning_GetRemainingCount(a0, Day_GetRound()) - s3;
                Hud_SetRemainingDigits(a0, (int)((float)s3 + ((float)d / (float)s1) * (float)s2));
            }
            if (((Mob *)a0->mob)->flags & 2) {
                Mob_Play(((Mob *)a0->mob), -1, 8, 0);
                a0->step = 14;
            }
            break;
        }
        case 14:
            if (((Mob *)a0->mob)->flags & 2) {
                a0->done = 1;
                a0->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Mob *)a0->mob));
        Mob_UpdateParts((MobLayout *)(((Mob *)a0->mob)->layout), 0, 0, 0);
        break;
    }
}
