#include "game/funcs.h"
#include "game/protos.h"
struct Vec3;

#ifdef __cplusplus
extern "C" {
#endif
float Vec3_DistanceSq();

void Vec3_Distance(Vec3 *arg0, Vec3 *arg1)
{
    Vfpu_Sqrtf(Vec3_DistanceSq());
}

#ifdef __cplusplus
}
#endif
