#include "game/effect.h"

extern "C" int Vfpu_Mat4Copy(void *, int);

extern "C" void Effect_SetMatrix(Effect *p0, void *p1)
{
    p0->flags = (p0->flags | 0x20);
    Vfpu_Mat4Copy(((char *)p0 + 16), (int)p1);
    Vfpu_Mat4Copy(((char *)p0 + 80), (int)p1);
}
