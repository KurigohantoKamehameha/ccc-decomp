#include "game/vec.h"
#include "game/key_anim.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/key_anim_funcs.h"

extern "C" {
struct P {
    int a, b;
    struct Vec3 direction;
    float spreadAngle;
    float spreadRandom;
};

void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)dirKeyAnim);
    if (k) {
        struct P *p = (P *)KeyAnim_GetKey(k, 0x1C, 0);
        dirKeyAnim->direction = p->direction;
        dirKeyAnim->spreadAngle = p->spreadAngle;
        dirKeyAnim->spreadRandom = p->spreadRandom;
        KeyAnim_CheckKeys((KeyAnim *)dirKeyAnim, k, 0x1C);
    }
}
}
