#include "game/random_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

float Random_FloatHalf(void)
{
    float var_f12;
    int temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (float)temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 2.3283064e-10f) - 0.5f;
}

#ifdef __cplusplus
}
#endif
