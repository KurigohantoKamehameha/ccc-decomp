#include "game/mob.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {

struct Color {
    int c;
};

struct Inner {
    Vec2W pos;
    char pad[0x10];
    int color;
};

struct Obj {
    char pad0[0x48];
    Mob *mob;
    int pad4C;
    Inner surface;
    char pad1[0x30];
    int activeState;
};

extern int D_08A294C4;
int SgPack_IsLoaded(Obj *);
int SgPack_GetImage(void);
void LayoutMob_GetPartPosNamed(Mob *, int, Vec2W *);
Color LayoutMob_GetPartColorNamed(Mob *, int);
void Surface_Draw(Inner *);
void Mob_Draw(void *, int, float, float);
void DayResult_DrawStats(Obj *);

void DayResult_Draw(Obj *o)
{
    if (SgPack_IsLoaded(o)) {
        Surface_SetResource(&o->surface, SgPack_GetImage());
        Vec2W v;
        LayoutMob_GetPartPosNamed(o->mob, D_08A294C4, &v);
        v.x -= 136.0f;
        o->surface.pos = v;
        Color c = LayoutMob_GetPartColorNamed(o->mob, D_08A294C4);
        int cur = o->surface.color;
        o->surface.color =
            (((c.c >> 24) & 0xFF) << 24) | (((cur >> 16) & 0xFF) << 16) | (((cur >> 8) & 0xFF) << 8) | (cur & 0xFF);
        Surface_Draw(&o->surface);
    }
    Mob_Draw(((void *)o->mob->layout), 0, 0.0f, 0.0f);
    if (o->activeState > 0 && o->activeState < 2) {
        DayResult_DrawStats(o);
    }
}
}
