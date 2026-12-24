#include "game/vec.h"
#include "game/key_anim_funcs.h"
#include "game/offset_anim_funcs.h"

extern "C" {
struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    struct Vec3 offset;
};

void OffsetAnim_Init(void *oArg, int k)
{
    O *o = (O *)oArg;
    KeyAnim_Clear((KeyAnim *)o);
    if (k) {
        struct Vec3 *src = (struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8);
        o->offset = *src;
        if (o->offset.x != 0.0f || o->offset.y != 0.0f || o->offset.z != 0.0f)
            o->active = 1;
        KeyAnim_CheckKeys((KeyAnim *)o, k, 0x14);
    }
}
}
