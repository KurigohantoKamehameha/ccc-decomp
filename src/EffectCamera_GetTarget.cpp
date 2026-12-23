#include "game/vec.h"

extern "C" {

struct S { char pad[0x330]; float x, y, z; };
extern S *D_08A27468;
Vec3 *EffectCamera_GetTarget(Vec3 *out) {
    if (out && D_08A27468) {
        Vec3 v;
        Vec3 *pv = &v;
        v.x = D_08A27468->x;
        v.y = D_08A27468->y;
        v.z = D_08A27468->z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}

}
