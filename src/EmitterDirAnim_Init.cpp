#include "game/vec.h"
#include "game/key_anim.h"

extern "C" {
struct P {
    int a, b;
    struct Vec3 direction;
    float spreadAngle;
    float spreadRandom;
};

void KeyAnim_Clear(struct DirKeyAnim *);
struct P *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(struct DirKeyAnim *, int, int);

void EmitterDirAnim_Init(struct DirKeyAnim *o, int k)
{
    KeyAnim_Clear(o);
    if (k) {
        struct P *p = KeyAnim_GetKey(k, 0x1C, 0);
        o->direction = p->direction;
        o->spreadAngle = p->spreadAngle;
        o->spreadRandom = p->spreadRandom;
        KeyAnim_CheckKeys(o, k, 0x1C);
    }
}
}
