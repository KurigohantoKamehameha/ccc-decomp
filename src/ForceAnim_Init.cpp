#include "game/vec.h"
#include "game/value_anims.h"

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

extern float D_08A1F750;
void KeyAnim_Clear(struct Obj *);
struct ForceKey *KeyAnim_GetKey(void *, int, int);
int ForceKeys_IsAccelerating(void *);
void KeyAnim_CheckKeys(struct Obj *, void *, int);
int ForceKeys_GetKind(void *);
float Random_Float01(void);
float ForceKeys_GetRandom(void *);
float Random_FloatHalf(void);

void ForceAnim_Init(void *s, void *a1)
{
    KeyAnim_Clear((Obj *)s);
    if (a1) {
        struct ForceKey *d = KeyAnim_GetKey(a1, 0x18, 0);
        float r;
        {
            unsigned char b = ForceKeys_IsAccelerating(a1);
            b &= 1;
            ((Obj *)s)->flags = (((Obj *)s)->flags & ~4) | (b << 2);
        }
        ((Obj *)s)->force = d->force;
        ((Obj *)s)->strength = (((Obj *)s)->flags & 4) ? 0.0f : d->strength;
        KeyAnim_CheckKeys((Obj *)s, a1, 0x18);
        if (ForceKeys_GetKind(a1) == 2) {
            ((Obj *)s)->angle = Random_Float01() * D_08A1F750 * 2.0f;
        }
        ((Obj *)s)->strengthScale = 1.0f;
        r = ForceKeys_GetRandom(a1);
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
