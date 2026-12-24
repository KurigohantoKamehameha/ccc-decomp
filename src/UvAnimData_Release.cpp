#include "game/uv_anim_data.h"
#include "game/funcs.h"
#include "game/anim_timing.h"

extern "C" void UvAnimData_Release(UvAnimData *uvAnimData)
{
    if (((AnimTiming *)uvAnimData->data)) {
        File_Free((int)((AnimTiming *)uvAnimData->data));
        uvAnimData->data = (void *)0;
    }
}
