#include "game/vec.h"
#include "game/value_anims.h"
#include "game/force_anim_funcs.h"
#include "game/force_keys_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/random_funcs.h"
#include "game/force_anim_globals.h"

extern "C" {
struct Obj {
    int time;
    signed char flags;
    char pad[3];
    struct Vec3 force;
    float strength;
    float angle;
    float strengthScale;
};

void ForceAnim_Init(void *s, void *a1)
{
    KeyAnim_Clear((KeyAnim *)((Obj *)s));
    if (a1) {
        struct ForceKey *d = (ForceKey *)KeyAnim_GetKey((int)a1, 0x18, 0);
        float r;
        {
            unsigned char b = ForceKeys_IsAccelerating((char *)a1);
            b &= 1;
            ((Obj *)s)->flags = (((Obj *)s)->flags & ~4) | (b << 2);
        }
        ((Obj *)s)->force = d->force;
        ((Obj *)s)->strength = (((Obj *)s)->flags & 4) ? 0.0f : d->strength;
        KeyAnim_CheckKeys((KeyAnim *)((Obj *)s), (int)a1, 0x18);
        if (ForceKeys_GetKind((char *)a1) == 2) {
            ((Obj *)s)->angle = Random_Float01() * D_08A1F750 * 2.0f;
        }
        ((Obj *)s)->strengthScale = 1.0f;
        r = ForceKeys_GetRandom((char *)a1);
        if (r != 0.0f) {
            float k = 1.0f - Random_FloatHalf() * r;
            ((Obj *)s)->flags |= 8;
            ((Obj *)s)->strengthScale = k;
            ((Obj *)s)->strength *= k;
        }
    } else {
        ((Obj *)s)->force.x = 0.0f;
        ((Obj *)s)->force.y = 0.0f;
        ((Obj *)s)->force.z = 0.0f;
        ((Obj *)s)->strength = 0.0f;
        ((Obj *)s)->angle = 0.0f;
        ((Obj *)s)->strengthScale = 1.0f;
    }
}
}
