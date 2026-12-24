#include "game/anim_timing.h"

struct C {
    char pad[0x18];
    void *vt;
    AnimTiming *data;
};

extern "C" void FileBuffer_Ctor(C *);

extern "C" C *UvAnimData_Ctor(C *c)
{
    FileBuffer_Ctor(c);
    c->data = 0;
    return c;
}
