#include "game/color.h"
#include "game/dungeon_hud.h"
#include "game/save.h"
#include "game/dungeon_hud_funcs.h"
#include "game/libc_funcs.h"
#include "game/dungeon_hud_globals.h"

extern "C" {
struct Part {
    int flags;
    char p4[0xC];
    int priority;
    char p14[0x170];

    union {
        Rgba color;
        unsigned int rgba;
    };

    char p188[0x24];
    float f1AC;
    char p1B0[0x20];
    float x, y;
    char p1D8[8];
};

struct Mdl {
    char p0[0x50];
    Part *f50;
    char p54[0x34];
    Part *parts;
};

struct Layout {
    int flags;
    Mdl *mdl;
    char p8[0xC];
    int animIndex;
};

extern const double D_089BBE38;
extern const char *D_08A29418[3];
void LayoutMob_ShowPartNamed(Layout *, const char *, int);
Part *LayoutMob_GetPartNamed(Layout *, const char *);
void Gfx_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int);
}

static inline float Clamp01(float x)
{
    float r = 0.0f;
    if (r <= x) {
        float hi = 1.0f;
        r = x;
        r = hi < r ? hi : r;
    }
    return r;
}

static inline float Ratio(float x, float n)
{
    return fabs(x - D_089BBE38) / n;
}

#define SHOW(v)                                                                                                        \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "sta_base_svt", v);                                              \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "sta_base_mst", v);                                              \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "no_svt_hp", v);                                                 \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "no_svt_mp", v);                                                 \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "no_mst_mp", v);                                                 \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_base00", v);                                              \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_base01", v);                                              \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_base02", v);                                              \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_00", v);                                                  \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_01", v);                                                  \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "gauge_02", v);                                                  \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "svt_name", v);                                                  \
    LayoutMob_ShowPartNamed(((Layout *)o->statusMob), "mst_name", v);

void DungeonHud_DrawCounters(DungeonHud *o)
{
    if (!o->visible) {
        SHOW(0)
        return;
    }
    SHOW(1)
    Part *part = ((Layout *)o->statusMob)->mdl->f50;
    int parts[3], ids[11], vals[3];
    char buf[0x28];
    float scale;
    parts[0] = 2;
    parts[1] = 3;
    parts[2] = 4;
    ids[0] = 0x1340016;
    ids[1] = 0x1340017;
    ids[2] = 0x1340018;
    ids[3] = 0x1340019;
    ids[4] = 0x134001A;
    ids[5] = 0x134001B;
    ids[6] = 0x134001C;
    ids[7] = 0x134001D;
    ids[8] = 0x134001E;
    ids[9] = 0x134001F;
    scale = 1.0f;
    if (((Layout *)o->statusMob)->animIndex == 2 && !(((Layout *)o->statusMob)->flags & 2)) {
        float n = 16.0f;
        scale = Clamp01(Ratio(part->f1AC, n));
    }
    vals[0] = (int)(g_Save.servantHp * scale);
    vals[1] = (int)(g_Save.servantMp * scale);
    vals[2] = (int)(g_Save.masterMp * scale);
    memset(buf, 0, 0x20);
    for (unsigned int k = 0; k < 3; k++) {
        Part *part = &((Layout *)o->statusMob)->mdl->parts[parts[k]];
        int any = 0;
        int v = vals[k];
        sprintf(buf, "%04d", v);
        for (int i = 0; i < 4; i++) {
            int d = buf[i] - '0';
            unsigned int color = 0;
            if (d)
                any = 1;
            const char *nm = D_08A29418[k];
            Part *t = LayoutMob_GetPartNamed(((Layout *)o->statusMob), nm);
            if (t) {
                if (!(any | d) && i != 3) {
                    Rgba c;
                    int a = (int)(t->color.a / 255.0f * 150.0f);
                    Rgba *q = &t->color;
                    {
                        signed char x = q->r, y = q->g, z = q->b;
                        c.r = x;
                        c.g = y;
                        c.b = z;
                    }
                    c.a = a;
                    color = *(unsigned int *)&c;
                } else {
                    color = t->rgba;
                }
            }
            Gfx_DrawSprite(
                part->x + 8.0f + i * 12, part->y + 8.0f, 1.0f, 1.0f, 0.0f, color, 0, 0, ids[d], 0, part->priority);
        }
    }
}
