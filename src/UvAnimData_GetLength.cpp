#include "game/uv_anim_data.h"
#include "game/anim_timing.h"
#include "game/uv_anim_data_funcs.h"

float UvAnimData_GetLength(UvAnimData *uvAnimData)
{
    AnimTiming *k = ((AnimTiming *)uvAnimData->data);
    if (!k)
        return 0.0f;
    return (k->frameCount - 1.0f) * k->frameTime;
}
