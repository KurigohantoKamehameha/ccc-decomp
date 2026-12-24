#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/vfpu_funcs.h"

void Effect_SetMatrix(Effect *p0, void *p1)
{
    p0->flags = (p0->flags | 0x20);
    Vfpu_Mat4Copy((Mat44A *)((char *)p0 + 16), (const Mat44A *)p1);
    Vfpu_Mat4Copy((Mat44A *)((char *)p0 + 80), (const Mat44A *)p1);
}
