#include "game/save.h"
#include "game/layout.h"
#include "game/surface_funcs.h"
#include "game/gauge_funcs.h"
#include "game/level_funcs.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"
extern "C" {
struct __attribute__((aligned(16))) V {
    float x, y;
    int z, w;

    V()
    {
        x = 0.0f;
        y = 0.0f;
    }

    void Set(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct Surf {
    V pos;
    char p[0x10];
    int color;
    char q[0x2C];
};

struct StatusMenu {
    char p[0x50];
    char lay[0x60];
    Surf a, b, c;
    char r[0x140];
    char g1[0x40], g2[0x40];
};

struct Stat {
    short f0, lv, f4, f6, f8, fA, fC, fE, f10, max, cur;
};

extern const char s_st_hp_01[1], s_shar_no_00_12[1];
extern const char *g_StatusMenuPlayerPanelSharNo0004Part, *g_StatusMenuStHpGage01Part, *g_StatusMenuShar32x3212Part,
    *g_StatusMenuSharNo0501Part, *g_StatusMenuSharNo0500Part;
extern int g_StatusRoundDigitImages[10];

inline void Alpha(Surf *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_UpdatePlayerPanel(StatusMenu *statusMenu)
{
    Stat *st = (Stat *)&g_Save.masterId;
    int max = st->max;
    int cur = st->cur;
    V a;
    Layout *layout = (Layout *)statusMenu->lay;
    Layout_GetPartPos(layout, Layout_FindPart(layout, s_st_hp_01), (Vec2 *)&a);
    a.y += 12.0f;
    LayoutColor ca = Layout_GetPartColorNamed(layout, g_StatusMenuPlayerPanelSharNo0004Part);
    {
        V e;
        Layout_GetPartPos(layout, Layout_FindPart(layout, s_shar_no_00_12), (Vec2 *)&e);
        statusMenu->c.pos = e;
        statusMenu->c.color = ca.word;
    }
    V b;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStHpGage01Part), (Vec2 *)&b);
    LayoutColor cb = Layout_GetPartColorNamed(layout, g_StatusMenuStHpGage01Part);
    Gauge_SetPos((Gauge *)statusMenu->g1, (const Pos2W *)&b);
    Gauge_SetColor((Gauge *)statusMenu->g1, cb.word);
    Gauge_SetRate((Gauge *)statusMenu->g1, max <= 0 ? 0.0f : (float)cur / (float)max);
    V c;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuShar32x3212Part), (Vec2 *)&c);
    LayoutColor cc = Layout_GetPartColorNamed(layout, g_StatusMenuShar32x3212Part);
    Gauge_SetPos((Gauge *)statusMenu->g2, (const Pos2W *)&c);
    int col = 0xC8FFFFFF;
    if (cc.rgba[3] < 0xC8)
        col = (cc.rgba[3] << 24) | 0xFFFFFF;
    Gauge_SetColor((Gauge *)statusMenu->g2, col);
    int need = Level_GetNextExp(g_Save.servantLevel);
    int rest = need - g_Save.nextExp;
    float rate = 0.0f;
    if (rest > 0)
        rate = (float)rest / (float)need;
    Gauge_SetRate((Gauge *)statusMenu->g2, rate);
    int lv = st->lv;
    int tens = lv / 10;
    if (tens < 0)
        tens = 0;
    else if (tens >= 10)
        tens = 9;
    {
        V d;
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuSharNo0501Part), (Vec2 *)&d);
        LayoutColor cd = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0501Part);
        if (tens == 0 && cd.rgba[3] > 0x96)
            cd.rgba[3] = 0x96;
        statusMenu->a.pos = d;
        Alpha(&statusMenu->a, cd.word);
        Surface_SetResource((Surface *)&statusMenu->a, g_StatusRoundDigitImages[tens]);
    }
    int ones = lv % 10;
    {
        V f;
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuSharNo0500Part), (Vec2 *)&f);
        LayoutColor cf = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0500Part);
        statusMenu->b.pos = f;
        Alpha(&statusMenu->b, cf.word);
        Surface_SetResource((Surface *)&statusMenu->b, g_StatusRoundDigitImages[ones]);
    }
}
}
