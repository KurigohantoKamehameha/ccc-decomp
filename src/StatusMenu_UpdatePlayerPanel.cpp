#include "game/save.h"
#include "game/layout.h"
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

union Color {
    int word;
    unsigned char rgba[4];
};

struct Surf {
    V pos;
    char p[0x10];
    int color;
    char q[0x2C];
};

struct S {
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
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, V *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Gauge_SetPos(void *, V *);
void Gauge_SetColor(void *, int);
void Gauge_SetRate(void *, float);
int Level_GetNextExp(int);
void Surface_SetResource(Surf *, int);

inline void Alpha(Surf *s, int c)
{
    int k = s->color;
    s->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_UpdatePlayerPanel(S *statusMenu)
{
    Stat *st = (Stat *)&g_Save.masterId;
    int max = st->max;
    int cur = st->cur;
    V a;
    Layout *l = (Layout *)statusMenu->lay;
    Layout_GetPartPos(l, Layout_FindPart(l, s_st_hp_01), &a);
    a.y += 12.0f;
    Color ca = Layout_GetPartColorNamed(l, g_StatusMenuPlayerPanelSharNo0004Part);
    {
        V e;
        Layout_GetPartPos(l, Layout_FindPart(l, s_shar_no_00_12), &e);
        statusMenu->c.pos = e;
        statusMenu->c.color = ca.word;
    }
    V b;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuStHpGage01Part), &b);
    Color cb = Layout_GetPartColorNamed(l, g_StatusMenuStHpGage01Part);
    Gauge_SetPos(statusMenu->g1, &b);
    Gauge_SetColor(statusMenu->g1, cb.word);
    Gauge_SetRate(statusMenu->g1, max <= 0 ? 0.0f : (float)cur / (float)max);
    V c;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuShar32x3212Part), &c);
    Color cc = Layout_GetPartColorNamed(l, g_StatusMenuShar32x3212Part);
    Gauge_SetPos(statusMenu->g2, &c);
    int col = 0xC8FFFFFF;
    if (cc.rgba[3] < 0xC8)
        col = (cc.rgba[3] << 24) | 0xFFFFFF;
    Gauge_SetColor(statusMenu->g2, col);
    int need = Level_GetNextExp(g_Save.servantLevel);
    int rest = need - g_Save.nextExp;
    float rate = 0.0f;
    if (rest > 0)
        rate = (float)rest / (float)need;
    Gauge_SetRate(statusMenu->g2, rate);
    int lv = st->lv;
    int tens = lv / 10;
    if (tens < 0)
        tens = 0;
    else if (tens >= 10)
        tens = 9;
    {
        V d;
        Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuSharNo0501Part), &d);
        Color cd = Layout_GetPartColorNamed(l, g_StatusMenuSharNo0501Part);
        if (tens == 0 && cd.rgba[3] > 0x96)
            cd.rgba[3] = 0x96;
        statusMenu->a.pos = d;
        Alpha(&statusMenu->a, cd.word);
        Surface_SetResource(&statusMenu->a, g_StatusRoundDigitImages[tens]);
    }
    int ones = lv % 10;
    {
        V f;
        Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuSharNo0500Part), &f);
        Color cf = Layout_GetPartColorNamed(l, g_StatusMenuSharNo0500Part);
        statusMenu->b.pos = f;
        Alpha(&statusMenu->b, cf.word);
        Surface_SetResource(&statusMenu->b, g_StatusRoundDigitImages[ones]);
    }
}
}
