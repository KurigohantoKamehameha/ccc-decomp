#include "game/anim_timing.h"
#include "game/file_buffer_funcs.h"
#include "game/uv_anim_data_funcs.h"

struct C {
    char pad[0x18];
    void *vt;
    AnimTiming *data;
};

void *UvAnimData_Ctor(void *cArg)
{
    C *c = (C *)cArg;
    FileBuffer_Ctor((FileBuffer *)c);
    c->data = 0;
    return c;
}
