#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/pad_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/types.h"
#include "game/vec.h"

extern "C" {
extern const char *D_08A2956C[6];
void Text_DrawFormatted(
    float, float, float, float, int, int, int, int, int, int, char *, int, unsigned int, int, int, int, int, int, int);
extern const char *D_08A29554[1];
extern char D_089BCD20[1];
extern char D_089BCD28[1];
extern char D_089BCD34[1];
}

struct T;

void Choice_Open(void)
{
    if (!g_Choice) {
        T *r = 0;
        T *p = (T *)Mem_New(0x290);
        if (p) {
            Choice_Ctor((int)p);
            r = p;
        }
        g_Choice = (Choice *)r;
        Choice_LoadAssets((int)r);
    }
}

void Choice_Close(void)
{
    if (g_Choice == 0) {
        return;
    }
    Mob_Delete((Mob *)g_Choice->mob);
    g_Choice->done = 0x1;
    g_Choice = 0;
    return;
}

void Choice_SetItem(int param_1, char *param_2, unsigned char param_3)
{
    if ((*(int *)&g_Choice) != 0) {
        strcpy((char *)((*(int *)&g_Choice) + param_1 * 0x40 + 0xc0), param_2);
        *(unsigned char *)((*(int *)&g_Choice) + param_1 + 0x280) = param_3;
    }
    return;
}

void Choice_Prepare(int p0)
{
    if (g_Choice != 0) {
        g_Choice->rowCount = p0;
        return;
    }
    return;
}

int Choice_ClearBg(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return g_Choice->row;
}

void Choice_Commit(int p0)
{
    if (g_Choice == 0) {
        return;
    }
    Choice_SetupParts((Choice *)g_Choice, p0, p0);
    return;
}

int Choice_IsDone(void)
{
    if (!(g_Choice == 0)) {
        return (g_Choice->flags & 0x1);
    }
    return 0x1;
}

int Choice_IsActive(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return ((unsigned int)(g_Choice->step ^ 0xA) < 1);
}

int Choice_Ctor(int param_1)
{
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Choice_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    *(unsigned int *)(param_1 + 0xb0) = 0;
    *(unsigned int *)(param_1 + 0xb4) = 0;
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 0xbc) = 6;
    memset((unsigned int *)(param_1 + 0xc0), 0, 0x1c0);
    memset((unsigned int *)(param_1 + 0x280), 0, 7);
    return param_1;
}

void Choice_Dtor(Choice *t, int f)
{
    if (t) {
        t->vtable = Choice_vtable;
        Layout_Dtor((Layout *)t->surface, 2);
        Task_Dtor((Task *)t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}

void Choice_LoadAssets(int param_1)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = (unsigned int)LayoutRes_Get(0x41, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    *(int *)(param_1 + 0x48) = iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x18;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 4);
    Task_SetEnabled((Task *)param_1, 0);
    return;
}

void Choice_DrawAll(Choice *o, int arg1, int arg2, int arg3)
{
    int i;
    Mob_Draw((Script *)(int)(((struct Mob *)o->mob)->layout), 0.0f, 0.0f, 0);
    for (i = 0; i < o->rowCount; i++)
        Choice_Draw(o, i);
    MenuIndicator_Draw((Layout *)o->surface);
}

struct Model;

struct LayoutData {
    int pad;
    Model *model;
};

struct ChoiceLayout {
    LayoutData *data;
};

struct Card {
    char pad[0x48];
    ChoiceLayout frame;
    char pad1[4];
    ChoiceLayout layout;
    char pad2[0x74 - 0x54];
    int iconCount;
    char pad3[0x90 - 0x78];
    Vec2A pos;

    void tint(LayoutColor c)
    {
        for (int i = 0; i < iconCount; i++) {
            Layout_SetPartAlpha((Layout *)&layout, i, c);
        }
    }
};

void Choice_Update(Card *card)
{
    Vec2A pos;
    Vec2A at;
    if ((*(void **)&g_GameState)) {
        return;
    }
    Choice_UpdateInput((Choice *)card);
    Mob_Update((Mob *)card->frame.data);
    RenderTask_UpdateAll((MobLayout *)card->frame.data->model);
    Mob_UpdateParts((MobLayout *)card->frame.data->model, 0, 0, 0);
    MenuIndicator_Update((Layout *)&card->layout);
    int part = Mob_FindPart((Script *)card->frame.data->model, D_089BCD18);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor((Script *)card->frame.data->model, part);
    card->tint(color);
    Mob_GetPartPos((Script *)card->frame.data->model, part, &pos);
    at.x = pos.x;
    at.y = pos.y;
    card->pos = at;
}

extern void Choice_DrawTask(int a, int b, int c, int d)
{
    Choice_DrawAll((Choice *)a, b, c, d);
}

struct Part {
    char p[0x10];
    int priority;
    char q[0x170];
    LayoutColor c;
    char r[0x48];
    float x, y;
    char s[8];
};

struct Lay {
    int f0;
    MobLayout *mob;
};

void Choice_Draw(Choice *s, int i)
{
    if (i >= 0 && (unsigned int)i < 6) {
        int n = Mob_FindPart((Script *)(((Lay *)s->mob)->mob), D_08A2956C[i]);
        if (n >= 0) {
            Part *p = &((Part *)((Lay *)s->mob)->mob->parts)[n];
            float x = p->x, y = p->y;
            int c = p->c.word;
            if (((unsigned char *)s + i)[0x280])
                c = (p->c.a << 24) | ((p->c.g >> 1) << 16) | ((p->c.g >> 1) << 8) | (p->c.r >> 1);
            if (s->row == i)
                c = (p->c.a << 24) | 0x48300D;
            Text_DrawFormatted(
                x, y + 8.0f, 1.0f, 1.0f, 15, -1, 4, 2, -1, 99, s->text[i], 0, c, 0, 0x200000, 0, p->priority, 0, 0);
        }
    }
}

void Choice_SetupParts(Choice *s0, int s1, int arg2)
{
    for (int zi = 0; zi < s0->rowCount; zi++) {
        int idx = Mob_FindPart((Script *)((MobLayout *)((Mob *)s0->mob)->layout), D_08A29554[zi]);
        if (idx >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags =
                ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags & ~4;
        }
    }
    for (int zi = s0->rowCount; zi < 6; zi++) {
        int idx = Mob_FindPart((Script *)((MobLayout *)((Mob *)s0->mob)->layout), D_08A29554[zi]);
        if (idx >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags |= 4;
        }
    }
    int root = Mob_FindPart((Script *)((MobLayout *)((Mob *)s0->mob)->layout), D_089BCD20);
    for (int zi = 0; zi < ((MobLayout *)((Mob *)s0->mob)->layout)->count; zi++) {
        if (root == zi) {
            continue;
        }
        Vec3A v;
        v.x = 0.0f;
        Vec3A *pk_v = &v;
        v.y = (float)(s0->rowCount * -21 / 2);
        v.z = 0.0f;
        Mob_SetPartOffset((Script *)((MobLayout *)((Mob *)s0->mob)->layout), zi, &v);
    }
    s0->row = s1;
    Choice_PositionCursor(s0);
    s0->step = 0;
    s0->flags &= ~1;
    Task_SetEnabled((Task *)s0, 1);
    MenuIndicator_Init((Layout *)s0->surface);
    Layout_SetPriority((Layout *)s0->surface, 0xC);
    Layout_SetLayer((Layout *)s0->surface, 0);
}

typedef struct LayoutSlot {
    int f0;
    void *mob;
} LayoutSlot;

void Choice_PositionCursor(Choice *screen)
{
    Vec4 position;
    int part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD28);
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f - (float)(screen->rowCount * 21 / 2);
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
    part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD34);
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
    part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD18);
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
}

typedef struct Pad {
    char pad00[0x54];
    int circlePressed;
} Pad;

extern "C" {
extern Pad g_Pad;
}

static inline bool Pad_Check(Pad *p)
{
    return p->circlePressed == 0;
}

static inline void PlaySe(int id, int b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, 0, 0x7F, 0x40);
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

static inline void PlaySe2(int b, int id)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, 0, 0x7F, 0x40);
}

void Choice_UpdateInput(Choice *a0)
{
    switch (a0->step) {
    case 0:
        Mob_Play((Mob *)(int)((Mob *)a0->mob), -1, 3, 0);
        a0->step = 1;
        break;
    case 1:
        if (((Mob *)a0->mob)->time == 0x700) {
            PlaySeB(0xF, false);
        }
        if (((Mob *)a0->mob)->time >= (a0->rowCount << 8) + 0xF00 || (((Mob *)a0->mob)->flags & 2)) {
            a0->step = 10;
        }
        break;
    case 10: {
        int moved = 0;
        if (Pad_Check(&g_Pad)) {
            if (a0->disabled[a0->row]) {
                PlaySeB(7, true);
            } else {
                a0->step = 0x14;
                PlaySeB(3, false);
                Mob_Play((Mob *)(int)((Mob *)a0->mob), -1, 4, 0);
            }
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 2) && a0->rowCount >= 2) {
            a0->row--;
            if (a0->row < 0) {
                a0->row = a0->rowCount - 1;
            }
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 4) && a0->rowCount >= 2) {
            a0->row++;
            if (a0->row >= a0->rowCount) {
                a0->row = 0;
            }
            moved = 1;
        }
        if (moved) {
            Choice_PositionCursor(a0);
            PlaySeB(2, true);
        }
        break;
    }
    case 0x14:
        if (((Mob *)a0->mob)->flags & 2) {
            a0->flags |= 1;
            Task_SetEnabled((Task *)a0, 0);
            MenuIndicator_Release((Layout *)((int *)&a0->surface));
        }
        break;
    }
}
