#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
float Vec3_DistanceSq();

void Vec3_Distance(void)
{
    Vfpu_Sqrtf(Vec3_DistanceSq());
}

#ifdef __cplusplus
}
#endif
