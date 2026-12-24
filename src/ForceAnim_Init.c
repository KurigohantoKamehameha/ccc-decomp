#include "game/vec.h"
#include "game/value_anims.h"
struct Obj {
    int time;
    signed char flags;
    char pad[3];
    struct Vec3 force;
    float strength;
    float angle;
    float strengthScale;
};
extern float D_08A1F750;
void KeyAnim_Clear(struct Obj *);
struct ForceKey *KeyAnim_GetKey(void *, int, int);
int func_089561C0(void *);
void KeyAnim_CheckKeys(struct Obj *, void *, int);
int func_089561B4(void *);
float Random_Float01(void);
float func_089561A8(void *);
float Random_FloatHalf(void);
void ForceAnim_Init(struct Obj *s, void *a1) {
    KeyAnim_Clear(s);
    if (a1) {
        struct ForceKey *d = KeyAnim_GetKey(a1, 0x18, 0);
        float r;
        {
            unsigned char b = func_089561C0(a1);
            b &= 1; s->flags = (s->flags & ~4) | (b << 2);
        }
        s->force = d->force;
        s->strength = (s->flags & 4) ? 0.0f : d->strength;
        KeyAnim_CheckKeys(s, a1, 0x18);
        if (func_089561B4(a1) == 2) {
            s->angle = Random_Float01() * D_08A1F750 * 2.0f;
        }
        s->strengthScale = 1.0f;
        r = func_089561A8(a1);
        if (r != 0.0f) {
            float k = 1.0f - Random_FloatHalf() * r;
            s->flags |= 8;
            s->strengthScale = k;
            s->strength *= k;
        }
    } else {
        s->force.x = 0.0f;
        s->force.y = 0.0f;
        s->force.z = 0.0f;
        s->strength = 0.0f;
        s->angle = 0.0f;
        s->strengthScale = 1.0f;
    }
}
