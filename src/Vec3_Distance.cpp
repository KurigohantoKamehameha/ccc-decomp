#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Vec3_Distance(Vec3 *arg0, Vec3 *arg1)
{
    Vfpu_Sqrtf(Vec3_DistanceSq(arg0, arg1));
}

#ifdef __cplusplus
}
#endif
