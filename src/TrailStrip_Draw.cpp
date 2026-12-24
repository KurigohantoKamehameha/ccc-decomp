#include "game/vec.h"
#include "game/trail_strip.h"

extern "C" {
void sceGuSetStatus(int, int);
void sceGuDepthMask(int);
void sceGuBlendFunc(int, int, int, int, int);
void Vfpu_Mat4Identity(struct Mat4 *);
void sceGuSetMatrix(int, struct Mat4 *);
void TrailStrip_DrawQuads(struct TrailStrip *, int, int, int, int, int, float);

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
    TrailStrip_DrawQuads(trailStrip, trailStrip->count, trailStrip->index, 0x20, trailStrip->texture, trailStrip->color, trailStrip->width);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(5, 1);
    sceGuSetStatus(1, 1);
}
}
