#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
float *Model_GetRotation(char **p, void *outArg)
{
    float *out = (float *)outArg;
    float m[16];
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)(*p + 0x40), 0x40);
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}
}
