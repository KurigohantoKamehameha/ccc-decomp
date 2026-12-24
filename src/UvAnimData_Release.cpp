#include "game/uv_anim_data.h"
#include "game/funcs.h"
#include "game/anim_timing.h"

extern "C" void UvAnimData_Release(UvAnimData *c)
{
    if (((AnimTiming *)c->data)) {
        File_Free((int)((AnimTiming *)c->data));
        c->data = (void *)0;
    }
}
