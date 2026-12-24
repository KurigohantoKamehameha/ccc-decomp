#include "game/named_id.h"
#include "game/screen_state.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/dungeon_select_funcs.h"
#include "game/flag_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/se_funcs.h"
#include "game/game_globals.h"
#include "game/layout_globals.h"

struct Color {
    int v;
};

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

struct Ent {
    char p[132];
    int seenFlag;
};
struct Ind;
extern "C" {
extern const ScreenStateFunc DungeonSelect_UpdateSelect_method;
extern const char D_089BCA10[], D_089BCA20[], D_089BCA40[], D_089BCA90[];
void Layout_Setup(void *, int, int, int, int, bool);
void Layout_SetFlags(void *, int);
int Layout_PlayMotion(void *, int, int, int);
int Layout_TryPlayMotion(void *, int, int, int);
int Layout_IsMotionStop(void *);
void Layout_SetPartNamed(void *, const char *, int);
int Layout_GetPartPriorityNamed(void *, const char *);
void Layout_SetPartPriorityNamed(void *, const char *, int);
int Layout_SetPartOffsetNamed(void *, const char *, float *);
void Layout_OverridePartColor(void *, int, Color);
void Layout_SetAllPartOffsets(void *, Vec2A *);
void Layout_SetLayer(void *, int);
void Layout_SetPriority(void *, int);
}

struct Ind {
    char p[0x24];
    int n;
    char q[0x38];

    void SetC(Color c)
    {
        for (int i = 0; i < n; i++)
            Layout_OverridePartColor(this, i, c);
    }

    void Fill(Color c) { SetC(c); }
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

extern "C" {
Ent *DungeonSelect_GetFloor(C *, int);
}

inline void Bump(Layout *l, const char *n, int d)
{
    Layout_SetPartPriorityNamed(l, n, Layout_GetPartPriorityNamed(l, n) + d);
}

extern "C" void DungeonSelect_UpdateIntro(C *c)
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
        Color k;
        int m = DungeonSelect_CountOpenFloors((int)c) - 1;
        if (m >= 0) {
            Msg g = c->sm.m;
            g.a = m;
            DungeonSelect_SetParam(&c->sm, &g);
            if (DungeonSelect_GetFloor(c, g.a)) {
                DungeonSelect_RefreshFloors((char *)c, g.a);
                int r = DungeonSelect_GetMaxChapter((int)c);
                DungeonSelect_ShowChapterParts((int)c, r);
                c->chapter = r;
                c->scrollY = r * -40.0f;
                Layout_SetPartOffsetNamed(&c->a, D_089BCAA0, &c->scrollX);
            }
        }
        MenuIndicator_Init((Layout *)&c->ind);
        k.v = 0;
        c->ind.SetC(k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&c->ind, &p);
        Layout_SetLayer(&c->ind, 1);
        Layout_SetPriority(&c->ind, 0xE);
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
            Ent *e = (Ent *)DungeonSelect_FindNewFloor((DungeonSelect *)c);
            if (e)
                Flag_Set(e->seenFlag, 1);
            Layout_TryPlayMotion(&c->b, 5, 0, 0);
            DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateSelect_method, 0);
        }
        break;
    }
}