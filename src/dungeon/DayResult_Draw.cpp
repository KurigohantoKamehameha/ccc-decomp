#include "game/panel_surface.h"
#include "game/day_result.h"
#include "game/mob.h"
#include "game/vec.h"
#include "game/day_result_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/surface_funcs.h"

extern "C" {
struct Color {
    int c;
};

extern int g_DayResultCharaPart;
Color LayoutMob_GetPartColorNamed(Mob *, int);
void Mob_Draw(void *, float, float, int);

void DayResult_Draw(void *o)
{
    if (SgPack_IsLoaded()) {
        Surface_SetResource((Surface *)(&(*(Surface *)&((DayResult *)o)->surface)), SgPack_GetImage());
        Vec2W v;
        LayoutMob_GetPartPosNamed(((DayResult *)o)->mob, g_DayResultCharaPart, (Vec4 *)&v);
        v.x -= 136.0f;
        (*(Vec2W *)&((DayResult *)o)->surface) = v;
        Color c = LayoutMob_GetPartColorNamed(((DayResult *)o)->mob, g_DayResultCharaPart);
        int cur = ((DayResult *)o)->surface.color;
        ((DayResult *)o)->surface.color =
            (((c.c >> 24) & 0xFF) << 24) | (((cur >> 16) & 0xFF) << 16) | (((cur >> 8) & 0xFF) << 8) | (cur & 0xFF);
        Surface_Draw((Surface *)(&(*(Surface *)&((DayResult *)o)->surface)));
    }
    Mob_Draw(((void *)((DayResult *)o)->mob->layout), 0.0f, 0.0f, 0);
    if (((DayResult *)o)->activeState > 0 && ((DayResult *)o)->activeState < 2) {
        DayResult_DrawStats(((DayResult *)o));
    }
}
}
