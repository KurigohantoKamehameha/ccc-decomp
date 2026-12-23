#include "game/vec.h"
#include "game/trail_strip.h"
void sceGuDisable(int, int); void sceGuDepthMask(int); void sceGuBlendFunc(int, int, int, int, int); void Vfpu_Mat4Identity(struct Mat4 *); void sceGuSetMatrix(int, struct Mat4 *); void TrailStrip_DrawQuads(struct TrailStrip *, int, int, int, int, int, float);
void TrailStrip_Draw(struct TrailStrip *o){ struct Mat4 m; sceGuDisable(1, 0); sceGuDisable(7, 0); sceGuDisable(9, 0); sceGuDisable(5, 0); sceGuDepthMask(0); sceGuBlendFunc(0, 2, 10, 0, -1); Vfpu_Mat4Identity(&m); sceGuSetMatrix(2, &m); TrailStrip_DrawQuads(o, o->count, o->index, 0x20, o->texture, o->color, o->width); sceGuDisable(9, 1); sceGuDisable(5, 1); sceGuDisable(1, 1); }
