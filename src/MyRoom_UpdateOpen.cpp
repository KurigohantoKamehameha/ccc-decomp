#include "game/screen_state.h"
#include "game/save.h"
#include "game/named_id.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/my_room_funcs.h"
#include "game/chara_viewer_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/game_globals.h"
#include "game/layout_globals.h"
#include "game/my_room_globals.h"
#include "game/chara_ids.h"

struct PMF {
    short d;
    short i;
    void *f;
};

struct Color {
    int v;
};

struct L {
    char p[96];
};
struct Ind;
extern "C" {
void Layout_Setup(void *, int, int, int, int, bool);
void Layout_SetFlags(void *, int);
int Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionStop(void *);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_Draw(void *);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_GetPartPos(void *, int, Vec2A *);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2A *, Vec2A *, const char *, Color, int, int);
void Layout_SetPartColor(void *, int, Color);
void Layout_SetLayer(void *, int);
void Layout_OverridePartColor(void *, int, Color);
void Layout_SetAllPartOffsets(void *, Vec2A *);
void Layout_SetPriority(void *, int);
int Layout_SetPartOffsetNamed(void *, const char *, Vec2A *);
void Layout_SetPartRgbNamed(void *, const char *, Color);
void Layout_SetPartSlotNamed(void *, const char *, int, int);
}

struct Ind {
    char p[0x24];
    int n;
    char q[0x18];
    Vec2A f40;
    char r[0x10];

    void SetC(Color c)
    {
        for (int i = 0; i < n; i++)
            Layout_OverridePartColor(this, i, c);
    }

    void SetD(Color c)
    {
        for (int i = 0; i < n; i++)
            Layout_SetPartColor(this, i, c);
    }
};

struct Obj {
    char p[0x80];

    Obj() { CharaViewer_Ctor((CharaViewer *)this); }

    static void *operator new(unsigned n) { return Mem_New(n); }
};

struct Info {
    int a, b, c, d, e, f;
    unsigned char g;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {}
};

struct SM {
    char p[16];
    int v;
    Info m;
};

struct C {
    char p[80];
    L a, b;
    SM sm;
    Ind ind;
    char q[0xC];
    Obj *view;
    char r[0x438];
    char ready;
};

extern "C" {
extern const ScreenStateFunc MyRoom_UpdateSelect_method;
extern const char D_089BD0E4[], D_089BD0F0[], D_089BD0F8[], D_089BD100[], D_089BCEE8[],
    D_089BCF00[], D_089BCF18[], D_089BCF30[], D_089BD108[], D_089BD110[];
}

extern "C" void MyRoom_UpdateOpen(C *c)
{
    Info info = c->sm.m;
    switch (c->sm.v) {
    case 0: {
        Vec2A p;
        c->view = new Obj;
        Layout_Setup(&c->a, 0x442, 0x442, 0x299, 0, true);
        Layout_PlayMotion(&c->a, 0, 1, 0);
        NamedId t[5] = {{D_089BD0E4, 0x134000C}, {D_089BD0F0, 0x134000C}, {D_089BD0C8, 0x134000C},
            {D_089BD0F8, 0x1340011}, {D_089BD100, 0x134000C}};
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++)
            Layout_SetPartNamed(&c->a, t[i].name, t[i].id);
        Layout_SetPartNamed(&c->a, D_089BCF48, 0x2990001);
        if (g_Save.playerId == 1) {
            Layout_SetPartSlotNamed(&c->a, D_089BCEE8, 0x2990019, 5);
            Layout_SetPartSlotNamed(&c->a, D_089BCF00, 0x2990019, 3);
            Layout_SetPartSlotNamed(&c->a, D_089BCF00, 0x2990019, 5);
            Layout_SetPartSlotNamed(&c->a, D_089BCF18, 0x2990019, 4);
            Layout_SetPartSlotNamed(&c->a, D_089BCF30, 0x2990019, 2);
            Layout_SetPartSlotNamed(&c->a, D_089BCF48, 0x2990019, 3);
        }
        Layout_Setup(&c->b, 0x445, 0x442, 0x299, 0, true);
        switch (g_Save.servantId) {
        case CHARA_SABER:
            Layout_SetPartNamed(&c->b, D_089BD108, 0x299003C);
            Layout_SetPartNamed(&c->b, D_089BD110, 0x299003D);
            break;
        case CHARA_ARCHER:
            Layout_SetPartNamed(&c->b, D_089BD108, 0x2990038);
            Layout_SetPartNamed(&c->b, D_089BD110, 0x2990039);
            break;
        case CHARA_CASTER:
            Layout_SetPartNamed(&c->b, D_089BD108, 0x299003E);
            Layout_SetPartNamed(&c->b, D_089BD110, 0x299003F);
            break;
        case CHARA_GILGAMESH:
            Layout_SetPartNamed(&c->b, D_089BD108, 0x299003A);
            Layout_SetPartNamed(&c->b, D_089BD110, 0x299003B);
            break;
        }
        Layout_SetLayer(&c->b, 1);
        Layout_SetFlags(&c->b, g_LayoutHidden);
        MenuIndicator_Init((Layout *)&c->ind);
        Color k;
        k.v = 0;
        c->ind.SetC(k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&c->ind, &p);
        Layout_SetPriority(&c->ind, 0xE);
        MyRoom_SetPhase((MyRoom *)&c->sm, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&c->a)) {
            c->ready = 1;
            MyRoom_SetState((ScreenState *)&c->sm, MyRoom_UpdateSelect_method, 0);
        }
        break;
    }
}