#include "game/vec.h"

struct O { char p[0x200]; int f200; int f204; int f208; float f20C; int f210; };
void sceGuDisable(int, int); void sceGuDepthMask(int); void sceGuBlendFunc(int, int, int, int, int); void Vfpu_Mat4Identity(struct Mat4 *); void sceGuSetMatrix(int, struct Mat4 *); void TrailStrip_DrawQuads(struct O *, int, int, int, int, int, float);
void TrailStrip_Draw(struct O *o){ struct Mat4 m; sceGuDisable(1, 0); sceGuDisable(7, 0); sceGuDisable(9, 0); sceGuDisable(5, 0); sceGuDepthMask(0); sceGuBlendFunc(0, 2, 10, 0, -1); Vfpu_Mat4Identity(&m); sceGuSetMatrix(2, &m); TrailStrip_DrawQuads(o, o->f210, o->f200, 0x20, o->f204, o->f208, o->f20C); sceGuDisable(9, 1); sceGuDisable(5, 1); sceGuDisable(1, 1); }
