#include "game/vec.h"
#include "game/trail_strip.h"
#include "game/psp_funcs.h"
#include "game/trail_strip_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void TrailStrip_Draw(TrailStrip *trailStrip)
{
    struct Mat4 m;
    sceGuSetStatus(1, 0);
    sceGuSetStatus(7, 0);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(5, 0);
    sceGuDepthMask(0);
    sceGuBlendFunc(0, 2, 10, 0, -1);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    TrailStrip_DrawQuads((const Vec3WA *)trailStrip, trailStrip->count, trailStrip->index, 0x20, trailStrip->texture, trailStrip->color, trailStrip->width);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(5, 1);
    sceGuSetStatus(1, 1);
}
}
