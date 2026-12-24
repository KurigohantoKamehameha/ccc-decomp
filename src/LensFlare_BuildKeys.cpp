#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
typedef struct Key {
    unsigned short t;
    char pad[0xE];
    float f;
} Key;

typedef struct Trail {
    char pad[8];
    void *keys;
    char padC[0xC8 - 0xC];
    float limit;
} Trail;

typedef struct Cam {
    char pad[0x38C];
    float shift;
} Cam;

extern Cam g_EffectWorkBuffer;
extern float D_08A1F750;
void LensFlare_GetEndPoint(Vec3 *, Vec3 *);
Key *KeyAnim_GetKey(void *, int, int);

int LensFlare_BuildKeys(Vec3 *out, int n, Trail *trail, Vec3 *from, Vec3 *to)
{
    Vec3 d;
    Vec3 s;
    float x;
    float k;
    int i;
    Key *key;
    LensFlare_GetEndPoint(to, from);
    Vfpu_Vec3Sub(&d, to, from);
    x = from->x;
    if (x < 240.0f) {
        k = D_08A1F750 * 0.5f * (x * 2.0f / 480.0f);
    } else if (x > 240.0f) {
        k = -(D_08A1F750 * 0.5f * (480.0f / x * 2.0f));
    } else {
        k = 0.0f;
    }
    g_EffectWorkBuffer.shift = k;
    for (i = 0; i < n; i++) {
        key = KeyAnim_GetKey(trail->keys, 0x20, i);
        Vfpu_Vec3Scale(&s, &d, key->f);
        Vfpu_Vec3Add(&out[i], from, &s);
        if ((float)key->t >= trail->limit)
            return i + 1;
    }
    return 0;
}
}
