#include "game/save.h"
#include "game/layout.h"
#include "game/status_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/chara_ids.h"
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

struct S {
    char p[0x50];
    char lay[0x310];
    Surf a[5], b[5], c[5], d[5];
};

extern const char s_st_class[1];
extern const char *g_StatusMenuStCls00Part, *g_StatusMenuStPointPart, *g_StatusMenuStAbiPart, *g_StatusMenuStRank08Part,
    *g_StatusMenuStRankBgPart;

inline void Alpha(Surf *s, int c)
{
    int k = s->color;
    s->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu)
{
    S *s = (S *)statusMenu;
    int id = -1;
    Layout *l = (Layout *)s->lay;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        id = 0x136001C;
        break;
    case CHARA_ARCHER:
        id = 0x136001D;
        break;
    case CHARA_CASTER:
        id = 0x136001E;
        break;
    case CHARA_GILGAMESH:
        id = 0x1360051;
        Layout_SetPartNamed(l, s_st_class, 0x136004C);
        break;
    case CHARA_ELIZABETH_PARTNER:
        id = 0x1360052;
        break;
    }
    Layout_SetPartNamed(l, g_StatusMenuStCls00Part, id);
    V a;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuStPointPart), (Vec2 *)&a);
    LayoutColor ca = Layout_GetPartColorNamed(l, g_StatusMenuStPointPart);
    V b;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuStAbiPart), (Vec2 *)&b);
    LayoutColor cb = Layout_GetPartColorNamed(l, g_StatusMenuStAbiPart);
    V c;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuStRank08Part), (Vec2 *)&c);
    LayoutColor cc = Layout_GetPartColorNamed(l, g_StatusMenuStRank08Part);
    V d;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuStRankBgPart), (Vec2 *)&d);
    LayoutColor cd = Layout_GetPartColorNamed(l, g_StatusMenuStRankBgPart);
    for (int i = 0; i < 5; i++) {
        s->a[i].pos = a;
        Alpha(&s->a[i], ca.word);
        a.y += 22.0f;
        s->b[i].pos = b;
        Alpha(&s->b[i], cb.word);
        b.y += 22.0f;
        s->c[i].pos = c;
        Alpha(&s->c[i], cc.word);
        c.y += 22.0f;
        s->d[i].pos = d;
        Alpha(&s->d[i], cd.word);
        d.y += 22.0f;
    }
}
}
