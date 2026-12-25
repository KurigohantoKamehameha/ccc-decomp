#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/speed_keys_funcs.h"
#include "game/value_anims.h"

void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)speedKeyAnim);
    if (k) {
        struct FloatKey *key = (FloatKey *)KeyAnim_GetKey(k, 0xC, 0);
        float f = Random_FloatHalf();
        float v = 1.0f - f * SpeedKeys_GetRandom((char *)k);
        speedKeyAnim->speed = v;
        speedKeyAnim->baseSpeed = key->value * v;
        KeyAnim_CheckKeys((KeyAnim *)speedKeyAnim, k, 0xC);
    }
}

struct K {
    char pad[3];
    char flags;
    int pad4;
    float a;
    char pad0C[8];
    float b;
};

struct E {
    int pad[2];
    float v;
};

void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        float a = ((K *)c)->a;
        *o = (((K *)c)->b - a) * f + a;
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)speedKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        *o = Math_CatmullRom(e0->v, e1->v, e2->v, e3->v, f);
    }
}

void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)speedKeyAnim, (void *)k, 0xC, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)speedKeyAnim, (void *)k, 0xC);
    if (f == 0.0f)
        return;
    SpeedAnim_Interpolate(speedKeyAnim, &speedKeyAnim->baseSpeed, (void *)k, 0xC, e, f);
    speedKeyAnim->baseSpeed *= speedKeyAnim->speed;
}
