#include "game/vec.h"

struct Data {
    int f0;
    int f4;
    struct Vec3 v;
    float f14;
};
struct Obj {
    int f0;
    signed char f4;
    char pad[3];
    struct Vec3 v;
    float f14;
    float f18;
    float f1C;
};
extern float D_08A1F750;
void KeyAnim_Clear(struct Obj *);
struct Data *KeyAnim_GetKey(void *, int, int);
int func_089561C0(void *);
void KeyAnim_CheckKeys(struct Obj *, void *, int);
int func_089561B4(void *);
float Random_Float01(void);
float func_089561A8(void *);
float Random_FloatHalf(void);
void ForceAnim_Init(struct Obj *s, void *a1) {
    KeyAnim_Clear(s);
    if (a1) {
        struct Data *d = KeyAnim_GetKey(a1, 0x18, 0);
        float r;
        {
            unsigned char b = func_089561C0(a1);
            b &= 1; s->f4 = (s->f4 & ~4) | (b << 2);
        }
        s->v = d->v;
        s->f14 = (s->f4 & 4) ? 0.0f : d->f14;
        KeyAnim_CheckKeys(s, a1, 0x18);
        if (func_089561B4(a1) == 2) {
            s->f18 = Random_Float01() * D_08A1F750 * 2.0f;
        }
        s->f1C = 1.0f;
        r = func_089561A8(a1);
        if (r != 0.0f) {
            float k = 1.0f - Random_FloatHalf() * r;
            s->f4 |= 8;
            s->f1C = k;
            s->f14 *= k;
        }
    } else {
        s->v.x = 0.0f;
        s->v.y = 0.0f;
        s->v.z = 0.0f;
        s->f14 = 0.0f;
        s->f18 = 0.0f;
        s->f1C = 1.0f;
    }
}
