#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/file_funcs.h"
#include "game/uv_anim_data_funcs.h"

void UvAnimData_Release(UvAnimData *uvAnimData)
{
    if (((AnimTiming *)uvAnimData->data)) {
        File_Free((void *)(int)((AnimTiming *)uvAnimData->data));
        uvAnimData->data = (void *)0;
    }
}
