#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_globals.h"
#include "game/dungeon_select_state_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/game_globals.h"
#include "game/game_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/named_id.h"
#include "game/pak_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern const ScreenStateFunc D_089BC778;
void Layout_Dtor(Layout *, int);
extern char D_089BC8C8[1];
extern char D_089BC8DC[1];
extern char D_089BC904[1];
extern char D_089BC92C[1];
extern char D_089BC954[1];
extern char D_089BC980[1];
extern const ScreenStateFunc D_089BC790;
extern char D_089BC9A4[];
extern const ScreenStateFunc D_089BC798;
extern int D_08A294CC[7];
extern char D_089BC9BC[1];
extern int DungeonSelect_GetFloor(DungeonSelect *p0, int p1);
extern int D_089BC9C8;
extern int D_089BC9E4;
extern int D_08A294E8;
extern const char D_089BCA10[];
extern const char D_089BCA20[];
extern const char D_089BCA40[];
extern const char D_089BCA90[];
extern const ScreenStateFunc DungeonSelect_LoadAssets_method, DungeonSelect_UpdateIntro_method,
    DungeonSelect_UpdateSelect_method;
}

bool DungeonSelect_Open(void)
{
    if (!g_DungeonSelect) {
        struct DungeonSelect *r = 0;
        struct DungeonSelect *p = (struct DungeonSelect *)Mem_New(0x320);
        if (p) {
            DungeonSelect_Ctor(p);
            r = p;
        }
        g_DungeonSelect = r;
    }
    return g_DungeonSelect != 0;
}

void DungeonSelect_Detach(void)
{
    if (g_DungeonSelect) {
        g_DungeonSelect->done = 1;
        g_DungeonSelect = 0;
    }
}

int DungeonSelect_Get(void)
{
    return (int)g_DungeonSelect;
}

typedef struct Sub {
    char p[8];
    unsigned char on;
} Sub;

void DungeonSelect_Update(DungeonSelect *dungeonSelect)
{
    Sub *s;
    DungeonSelect_CallState((char *)dungeonSelect + 0x110, dungeonSelect);
    FadeRect_Update((Rect *)((char *)dungeonSelect + 0x2C0));
    PopupDialog_Update((SvtSelect *)((char *)dungeonSelect + 0x190));
    Layout_Update((Layout *)((char *)dungeonSelect + 0x50));
    Layout_Update((Layout *)((char *)dungeonSelect + 0xB0));
    MenuIndicator_Update((Layout *)((char *)dungeonSelect + 0x130));
    s = ((Sub *)&dungeonSelect->cursor);
    if (s->on == 1)
        DungeonSelect_Detach();
}

DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect)
{
    Task_Ctor((Task *)dungeonSelect, 0);
    dungeonSelect->vtable = DungeonSelect_vtable;
    Layout_Init(&dungeonSelect->background);
    Layout_Init(&dungeonSelect->main);
    DungeonSelectState_Ctor(dungeonSelect->state);
    Layout_Ctor(&dungeonSelect->popup);
    PopupDialog_Ctor((PopupDialog *)dungeonSelect->dialog);
    FadeRect_Ctor((FadeRect *)dungeonSelect->fade, 0xB2000000, 10, 0, 0);
    dungeonSelect->data = 0;
    dungeonSelect->scrollX = 0.0f;
    dungeonSelect->scrollY = 0.0f;
    dungeonSelect->entries = 0;
    dungeonSelect->entryCount = 0;
    dungeonSelect->requestArea = -1;
    dungeonSelect->requestEntry = 0;
    dungeonSelect->chapter = -1;
    g_GameState.flags |= GAME_SCREEN_OPEN;
    FieldUi_Disable(0);
    Field_RunScript(2);
    GameState_Set(1);
    Task_AddChild((Task *)g_RootTask, (Task *)dungeonSelect);
    Task_SetPriority((Task *)dungeonSelect, 7);
    DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC778, 0);
    return dungeonSelect;
}

void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag)
{
    if (dungeonSelect) {
        dungeonSelect->vtable = DungeonSelect_vtable;
        if (dungeonSelect->requestArea >= 0)
            Field_RequestArea(dungeonSelect->requestArea, dungeonSelect->requestEntry);
        else {
            FieldUi_Enable();
            Field_RunScript(1);
        }
        GameState_Set(0);
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        FadeRect_Dtor(dungeonSelect->fade, 2);
        PopupDialog_Dtor((PopupDialog *)dungeonSelect->dialog, 2);
        Layout_Dtor(&dungeonSelect->popup, 2);
        DungeonSelectState_Dtor(dungeonSelect->state, 2);
        Layout_Delete(&dungeonSelect->main, 2);
        Layout_Delete(&dungeonSelect->background, 2);
        Task_Dtor((Task *)dungeonSelect, 0);
        if (flag & 1)
            Mem_Free(dungeonSelect);
    }
}

void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        Pak_Request(D_089BC8C8, 0, -1, 0, 0);
        DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_LoadAssets_method, false);
        break;
    }
}

void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        if (LayoutRes_Load(D_089BC8DC, 0x42E, (void *)1) == 0 || LayoutRes_Load(D_089BC904, 0x42F, (void *)1) == 0 ||
            ResTable_Add(D_089BC92C, 0x42E) == 0 || TexBank_Load(D_089BC954, 0x26C, 0) == 0) {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x42E) != 0 && LayoutRes_CenterScripts(0x42F) != 0) {
            Sound_LoadBank((Sound *)g_Sound, 0xA);
            DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
            break;
        }
        DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
        return;
    case 1: {
        unsigned int size = 0;
        void *p;
        p = dungeonSelect->data = File_Load(D_089BC980, 0, (int *)&size, -1, 0, 0);
        if (p != 0) {
            dungeonSelect->entries = p;
            dungeonSelect->entryCount = size / 0x90;
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method, 0);
        } else {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, D_089BC788, 0);
        }
        break;
    }
    }
}

void DungeonSelect_UpdateOpen(DungeonSelect *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->background, 2, 0, 0);
        Layout_ResetStep(&menu->background);
        if (menu->requestArea >= 0)
            Layout_PlayMotion(&menu->main, 6, 0, 0);
        else
            Layout_PlayMotion(&menu->main, 7, 0, 0);
        FadeRect_FadeOut((FadeRect *)menu->fade);
        DungeonSelect_SetPhase((DungeonSelect *)menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->background) && Layout_IsMotionStop(&menu->main))
            DungeonSelect_SetState((ScreenState *)menu->state, D_089BC788, 0);
        break;
    }
}

void DungeonSelect_Unload(void *arg0)
{
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0xB0));
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0x50));
    File_Free((void *)(*(int *)((char *)arg0 + 0x300)));
    Sound_FreeBank((Sound *)g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    DungeonSelect_SetState((ScreenState *)(void *)((signed char *)arg0 + 0x110), D_089BC790, 0);
}

void DungeonSelect_ReleasePack(int p0)
{
    Pak_Release((int)((&D_089BC9A4)));
    DungeonSelect_SetState((ScreenState *)(p0 + 272), D_089BC798, 0);
}

struct V {
    int a;
    int b;
    bool f;
};

void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect)
{
    struct V t;
    t.a = dungeonSelect->cursor;
    t.b = dungeonSelect->choice;
    t.f = true;
    DungeonSelect_SetParam(dungeonSelect->state, &t);
}

typedef struct Ent {
    int a;
    int b;
} Ent;

extern "C" {
extern Ent D_089BC828[1];
}

void DungeonSelect_RefreshFloors(char *o, int sel)
{
    int start, pad;
    unsigned int i;
    if (sel < 0)
        return;
    start = 0;
    pad = 3 - sel;
    if (pad < 0) {
        start = -pad;
        pad = 0;
    }
    Layout_SetPartNamed((Layout *)(o + 0xB0), D_089BC9BC, D_089BC828[sel].b);
    for (i = 0; i < 7; i++) {
        int w = D_08A294CC[i];
        if (!DungeonSelect_GetFloor((DungeonSelect *)o, start))
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
        else if ((int)i < pad)
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
        else if ((unsigned int)start < 20) {
            Layout_SetPartNamed((Layout *)(o + 0xB0), (const char *)w, D_089BC828[start].a);
            start++;
        } else
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
    }
}

void DungeonSelect_ShowChapterParts(int arg0, int arg1)
{
    int *var_s0;
    int *var_s1;
    int *var_s2;
    int temp_s3;
    int temp_s5;
    int var_a0;
    int var_s4;

    if ((arg1 >= 0) && ((unsigned int)arg1 < 7U)) {
        temp_s5 = DungeonSelect_GetMaxChapter(arg0);
        var_s4 = 0;
        temp_s3 = arg0 + 0x50;
        var_s2 = &D_08A294E8;
        var_s1 = &D_089BC9E4;
        var_s0 = &D_089BC9C8;
        do {
            Layout_ClearPartImageNamed((Layout *)temp_s3, (const char *)*var_s2);
            var_a0 = *var_s1;
            if (temp_s5 >= var_s4) {
                var_a0 = *var_s0;
            }
            Layout_SetPartNamed((Layout *)temp_s3, (const char *)*var_s2, var_a0);
            var_s4 += 1;
            var_s2 = (int *)((signed char *)var_s2 + 4);
            var_s1 = (int *)((signed char *)var_s1 + 4);
            var_s0 = (int *)((signed char *)var_s0 + 4);
        } while ((unsigned int)var_s4 < 7U);
    }
}

int DungeonSelect_CountOpenFloors(int param_1)
{
    int iVar3;
    int iVar1;
    int iVar2;

    iVar3 = 0;
    iVar2 = 0;
    if (iVar2 < *(int *)(param_1 + 0x308)) {
        do {
            iVar1 = DungeonSelect_GetFloor((DungeonSelect *)param_1, iVar2);
            if (iVar1 != 0) {
                iVar3 = iVar3 + 1;
            }
            iVar2 = iVar2 + 1;
        } while (iVar2 < *(int *)(param_1 + 0x308));
    }
    return iVar3;
}

int DungeonSelect_GetFloorName(void *arg0, int arg1)
{
    int r0 = DungeonSelect_GetFloor((DungeonSelect *)arg0, arg1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = strlen((const char *)r0);
    if (r1 <= 0) {
        return 0;
    }
    return r0;
}

int DungeonSelect_GetMaxChapter(int param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    iVar4 = -1;
    iVar1 = DungeonSelect_CountOpenFloors(param_1);
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            iVar2 = DungeonSelect_GetFloor((DungeonSelect *)param_1, iVar3);
            if (iVar2 != 0) {
                if (iVar4 < *(int *)(iVar2 + 0x60)) {
                    iVar4 = *(int *)(iVar2 + 0x60);
                }
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return iVar4;
}

typedef struct E {
    char p[0x7C];
    int openFlag;
    int clearFlag;
    int seenFlag;
    char p2[0x90 - 0x88];
} E;

void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect)
{
    int i;
    for (i = 0; i < dungeonSelect->entryCount; i++) {
        E *e = &((E *)dungeonSelect->entries)[i];
        if (Flag_Get(e->openFlag) && !Flag_Get(e->seenFlag))
            return &((E *)dungeonSelect->entries)[i];
    }
    return 0;
}

struct S {
    char pad[0x30];
    char v[4];
};

void *DungeonSelect_GetNewFloorChapter(int a)
{
    S *p = (S *)DungeonSelect_FindNewFloor((DungeonSelect *)a);
    if (!p)
        return 0;
    return p->v;
}

struct Msg {
    int a;
    int b;
    unsigned char c;

    Msg(const Msg &o) : a(o.a), b(o.b), c(o.c) {}
};

struct SM {
    char p[16];
    int v;
    Msg m;
};

struct UpdateIntroEnt {
    char p[132];
    int seenFlag;
};

struct Ind;

struct Ind {
    char p[0x24];
    int n;
    char q[0x38];

    void SetC(LayoutColor c)
    {
        for (int i = 0; i < n; i++)
            Layout_OverridePartColor((Layout *)this, i, c);
    }

    void Fill(LayoutColor c) { SetC(c); }
};

struct C {
    char p[80];
    Layout a, b;
    SM sm;
    Ind ind;
    char d190[256];
    int dialogState;
    char q[0x2C];
    char fade[0x30];
    float scrollX, scrollY;
    char r[20];
    int requestArea, requestEntry, chapter;
};

inline void Bump(Layout *l, const char *n, int d)
{
    Layout_SetPartPriorityNamed(l, n, Layout_GetPartPriorityNamed(l, n) + d);
}

extern "C" {
extern void DungeonSelect_UpdateIntro(C *c)
{
    switch (c->sm.v) {
    case 0: {
        Vec2A p;
        Layout_Setup(&c->a, 0x42E, 0x42E, 0x26C, 0, true);
        Layout_SetFlags(&c->a, D_08A2933C);
        Layout_PlayMotion(&c->a, 0, 0, 0);
        Layout_Setup(&c->b, 0x42F, 0x42E, 0x26C, 0, true);
        Layout_PlayMotion(&c->b, 3, 0, 0);
        NamedId t[2] = {{D_089BCA90, 0x1340058}, {D_089BCA40, 0x1340058}};
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++)
            Layout_SetPartNamed(&c->b, t[i].name, t[i].id);
        Bump(&c->b, D_089BCA10, 2);
        Bump(&c->b, D_089BCA20, 2);
        Bump(&c->b, D_089BCA90, 1);
        Bump(&c->b, D_089BCA40, 1);
        DungeonSelect_RefreshFloors((char *)c, 0);
        int n = 0;
        DungeonSelect_ShowChapterParts((int)c, n);
        c->chapter = n;
        FadeRect_FadeIn((FadeRect *)c->fade);
        LayoutColor k;
        int m = DungeonSelect_CountOpenFloors((int)c) - 1;
        if (m >= 0) {
            Msg g = c->sm.m;
            g.a = m;
            DungeonSelect_SetParam(&c->sm, &g);
            if (DungeonSelect_GetFloor((DungeonSelect *)c, g.a)) {
                DungeonSelect_RefreshFloors((char *)c, g.a);
                int r = DungeonSelect_GetMaxChapter((int)c);
                DungeonSelect_ShowChapterParts((int)c, r);
                c->chapter = r;
                c->scrollY = r * -40.0f;
                Layout_SetPartOffsetNamed(&c->a, D_089BCAA0, (const Vec2 *)&c->scrollX);
            }
        }
        MenuIndicator_Init((Layout *)&c->ind);
        k.word = 0;
        c->ind.SetC(k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets((Layout *)&c->ind, (const Vec2 *)&p);
        Layout_SetLayer((Layout *)&c->ind, 1);
        Layout_SetPriority((Layout *)&c->ind, 0xE);
        DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&c->a) && Layout_IsMotionStop(&c->b)) {
            void *e = DungeonSelect_GetNewFloorChapter((int)c);
            if (e) {
                PopupDialog_SetNoPause((PopupDialog *)c->d190, 1);
                PopupDialog_SetMode((PopupDialog *)c->d190, 1);
                PopupDialog_SetLayer((PopupDialog *)c->d190, 1);
                PopupDialog_SetText((PopupDialog *)c->d190, (const char *)e, 0);
                Se_Play(6);
                DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 2);
            } else {
                Layout_TryPlayMotion(&c->b, 5, 0, 0);
                DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateSelect_method, 0);
            }
        }
        break;
    case 2:
        if (c->dialogState == 3) {
            UpdateIntroEnt *e = (UpdateIntroEnt *)DungeonSelect_FindNewFloor((DungeonSelect *)c);
            if (e)
                Flag_Set(e->seenFlag, 1);
            Layout_TryPlayMotion(&c->b, 5, 0, 0);
            DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateSelect_method, 0);
        }
        break;
    }
}
}

struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF current;
    struct PMF previous;
    int phase;
    int cursor;
    int choice;
    unsigned char finished;
};

extern "C" {
extern struct PMF D_089BCA00;
}

void *DungeonSelectState_Ctor(void *sArg)
{
    O *s = (O *)sArg;
    s->current = D_089BCA00;
    s->previous = D_089BCA00;
    s->phase = 0;
    s->cursor = 0;
    s->choice = 0;
    s->finished = 0;
    return s;
}

void DungeonSelectState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void DungeonSelect_CallState(const void *f, DungeonSelect *dungeonSelect)
{
    if (*((const Fn *)f))
        (((O *)dungeonSelect)->**((const Fn *)f))();
}

void DungeonSelect_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

extern void DungeonSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DungeonSelect_SetStateRef(state, &copy, force);
}

void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int x)
{
    dungeonSelect->phase = x;
}

struct SetParamMsg {
    int a;
    int b;
    unsigned char c;
};

inline bool operator==(const SetParamMsg &x, const SetParamMsg &y)
{
    return x.a == y.a && x.b == y.b && x.c == y.c;
}

struct SetParamView {
    char pad[0x14];
    SetParamMsg m;
};

inline bool operator!=(const SetParamMsg &x, const SetParamMsg &y)
{
    return !(x == y);
}

void DungeonSelect_SetParam(void *s, const void *m)
{
    if (*((const SetParamMsg *)m) != ((SetParamView *)s)->m)
        ((SetParamView *)s)->m = *((const SetParamMsg *)m);
}

bool DungeonSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool DungeonSelect_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DungeonSelect_StateRefEquals(state, &copy);
}
