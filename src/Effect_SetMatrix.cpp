#include "game/effect.h"

extern "C" int Vfpu_Mat4Copy(void *, int);

extern "C" int Effect_SetMatrix(Effect *p0, int p1)
{
    p0->flags = (p0->flags | 0x20);
    Vfpu_Mat4Copy(((char *)p0 + 16), p1);
    int r1 = Vfpu_Mat4Copy(((char *)p0 + 80), p1);
    return r1;
}
