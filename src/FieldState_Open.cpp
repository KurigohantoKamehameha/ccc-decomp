#include "game/field_scene_funcs.h"
#include "game/field_state_funcs.h"

struct S1;

struct S1 {
    char pad0[0x4];
    unsigned char f4;
};

int FieldState_Open(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    int r0 = FieldScene_Create(p0->f4);
    if (r0 == 0) {
        return 0;
    }
    FieldScene_OpenCurrent();
    return 0x1;
}
