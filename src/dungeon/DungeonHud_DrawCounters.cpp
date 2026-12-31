#include "game/ref.h"
#include "game/addr.h"
#include "game/color.h"
#include "game/dungeon_hud.h"
#include "game/save.h"
#include "game/dungeon_hud_funcs.h"
#include "game/libc_funcs.h"
#include "game/dungeon_hud_globals.h"
#include "game/gfx_funcs.h"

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
    REF(Part) f50;
    char p54[0x34];
    REF(Part) parts;
};

struct Layout {
    int flags;
    REF(Mdl) mdl;
    char p8[0xC];
    int animIndex;
};

extern const double g_RatioOrigin;
extern REF(const char) g_DungeonHudCounterParts[3];
bool LayoutMob_ShowPartNamed(Layout *, const char *, bool);
Part *LayoutMob_GetPartNamed(Layout *, const char *);
}

static inline float Clamp01(float value)
{
    float result = 0.0f;
    if (result <= value) {
        float maximum = 1.0f;
        result = value;
        result = maximum < result ? maximum : result;
    }
    return result;
}

static inline float Ratio(float value, float range)
{
    return fabs(value - g_RatioOrigin) / range;
}

#define SHOW(v)                                                                                                        \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "sta_base_svt", v);                                            \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "sta_base_mst", v);                                            \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "no_svt_hp", v);                                               \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "no_svt_mp", v);                                               \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "no_mst_mp", v);                                               \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_base00", v);                                            \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_base01", v);                                            \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_base02", v);                                            \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_00", v);                                                \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_01", v);                                                \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "gauge_02", v);                                                \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "svt_name", v);                                                \
    LayoutMob_ShowPartNamed(((Layout *)hud->statusMob), "mst_name", v);

void DungeonHud_DrawCounters(DungeonHud *hud)
{
    if (!hud->visible) {
        SHOW(0)
        return;
    }
    SHOW(1)
    Part *part = ((Layout *)hud->statusMob)->mdl->f50;
    int parts[3], digitImages[11], values[3];
    char buf[0x28];
    float scale;
    parts[0] = 2;
    parts[1] = 3;
    parts[2] = 4;
    digitImages[0] = 0x1340016;
    digitImages[1] = 0x1340017;
    digitImages[2] = 0x1340018;
    digitImages[3] = 0x1340019;
    digitImages[4] = 0x134001A;
    digitImages[5] = 0x134001B;
    digitImages[6] = 0x134001C;
    digitImages[7] = 0x134001D;
    digitImages[8] = 0x134001E;
    digitImages[9] = 0x134001F;
    scale = 1.0f;
    if (((Layout *)hud->statusMob)->animIndex == 2 && !(((Layout *)hud->statusMob)->flags & 2)) {
        float frames = 16.0f;
        scale = Clamp01(Ratio(part->f1AC, frames));
    }
    values[0] = (int)(g_Save.servantHp * scale);
    values[1] = (int)(g_Save.servantMp * scale);
    values[2] = (int)(g_Save.masterMp * scale);
    memset(buf, 0, 0x20);
    for (unsigned int counter = 0; counter < 3; counter++) {
        Part *part = &((Layout *)hud->statusMob)->mdl->parts[parts[counter]];
        int any = 0;
        int value = values[counter];
        sprintf(buf, "%04d", value);
        for (int i = 0; i < 4; i++) {
            int digit = buf[i] - '0';
            unsigned int color = 0;
            if (digit)
                any = 1;
            const char *partName = g_DungeonHudCounterParts[counter];
            Part *named = LayoutMob_GetPartNamed(((Layout *)hud->statusMob), partName);
            if (named) {
                if (!(any | digit) && i != 3) {
                    Rgba faded;
                    int alpha = (int)(named->color.a / 255.0f * 150.0f);
                    Rgba *partColor = &named->color;
                    {
                        signed char x = partColor->r, y = partColor->g, z = partColor->b;
                        faded.r = x;
                        faded.g = y;
                        faded.b = z;
                    }
                    faded.a = alpha;
                    color = *(unsigned int *)&faded;
                } else {
                    color = named->rgba;
                }
            }
            Gfx_DrawSprite(part->x + 8.0f + i * 12, part->y + 8.0f, 1.0f, 1.0f, 0.0f, color, 0, 0, digitImages[digit],
                0, part->priority);
        }
    }
}
