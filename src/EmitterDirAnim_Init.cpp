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

void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int k)
{
    KeyAnim_Clear(dirKeyAnim);
    if (k) {
        struct P *p = KeyAnim_GetKey(k, 0x1C, 0);
        dirKeyAnim->direction = p->direction;
        dirKeyAnim->spreadAngle = p->spreadAngle;
        dirKeyAnim->spreadRandom = p->spreadRandom;
        KeyAnim_CheckKeys(dirKeyAnim, k, 0x1C);
    }
}
}
