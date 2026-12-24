#include "game/random_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

float Random_FloatSigned(void)
{
    float var_f12;
    int temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (float)temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 4.656613e-10f) - 1.0f;
}

#ifdef __cplusplus
}
#endif
