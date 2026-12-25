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
#include "game/layout_funcs.h"
#include "game/mob.h"

struct PMF {
    short d;
    short i;
    void *f;
};

struct L {
    char p[96];
};
struct Ind;

struct Ind {
    char p[0x24];
    int n;
    char q[0x18];
    Vec2A f40;
    char r[0x10];

    void SetC(LayoutColor c)
    {
        for (int i = 0; i < n; i++)
            Layout_OverridePartColor((Layout *)this, i, c);
    }

    void SetD(LayoutColor c)
    {
        for (int i = 0; i < n; i++)
            Layout_SetPartColor((Layout *)this, i, c);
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
extern const char D_089BD0E4[], D_089BD0F0[], D_089BD0F8[], D_089BD100[], D_089BCEE8[], D_089BCF00[], D_089BCF18[],
    D_089BCF30[], D_089BD108[], D_089BD110[];
}

extern "C" void MyRoom_UpdateOpen(C *c)
{
    Info info = c->sm.m;
    switch (c->sm.v) {
    case 0: {
        Vec2A p;
        c->view = new Obj;
        Layout_Setup((Layout *)&c->a, 0x442, 0x442, 0x299, 0, true);
        Layout_PlayMotion((Layout *)&c->a, 0, 1, 0);
        NamedId t[5] = {{D_089BD0E4, 0x134000C}, {D_089BD0F0, 0x134000C}, {D_089BD0C8, 0x134000C},
            {D_089BD0F8, 0x1340011}, {D_089BD100, 0x134000C}};
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++)
            Layout_SetPartNamed((Layout *)&c->a, t[i].name, t[i].id);
        Layout_SetPartNamed((Layout *)&c->a, D_089BCF48, 0x2990001);
        if (g_Save.playerId == 1) {
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCEE8, 0x2990019, 5);
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCF00, 0x2990019, 3);
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCF00, 0x2990019, 5);
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCF18, 0x2990019, 4);
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCF30, 0x2990019, 2);
            Layout_SetPartSlotNamed((Layout *)&c->a, D_089BCF48, 0x2990019, 3);
        }
        Layout_Setup((Layout *)&c->b, 0x445, 0x442, 0x299, 0, true);
        switch (g_Save.servantId) {
        case CHARA_SABER:
            Layout_SetPartNamed((Layout *)&c->b, D_089BD108, 0x299003C);
            Layout_SetPartNamed((Layout *)&c->b, D_089BD110, 0x299003D);
            break;
        case CHARA_ARCHER:
            Layout_SetPartNamed((Layout *)&c->b, D_089BD108, 0x2990038);
            Layout_SetPartNamed((Layout *)&c->b, D_089BD110, 0x2990039);
            break;
        case CHARA_CASTER:
            Layout_SetPartNamed((Layout *)&c->b, D_089BD108, 0x299003E);
            Layout_SetPartNamed((Layout *)&c->b, D_089BD110, 0x299003F);
            break;
        case CHARA_GILGAMESH:
            Layout_SetPartNamed((Layout *)&c->b, D_089BD108, 0x299003A);
            Layout_SetPartNamed((Layout *)&c->b, D_089BD110, 0x299003B);
            break;
        }
        Layout_SetLayer((Layout *)&c->b, 1);
        Layout_SetFlags((Layout *)&c->b, g_LayoutHidden);
        MenuIndicator_Init((Layout *)&c->ind);
        LayoutColor k;
        k.word = 0;
        c->ind.SetC(k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets((Layout *)&c->ind, (const Vec2 *)&p);
        Layout_SetPriority((Layout *)&c->ind, 0xE);
        MyRoom_SetPhase((MyRoom *)&c->sm, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop((Layout *)&c->a)) {
            c->ready = 1;
            MyRoom_SetState((ScreenState *)&c->sm, MyRoom_UpdateSelect_method, 0);
        }
        break;
    }
}