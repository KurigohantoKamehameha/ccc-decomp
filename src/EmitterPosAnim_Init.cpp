#include "game/vec.h"
#include "game/key_anim.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/key_anim_funcs.h"

extern "C" {
void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)posKeyAnim);
    if (k) {
        posKeyAnim->position = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8);
        KeyAnim_CheckKeys((KeyAnim *)posKeyAnim, k, 0x14);
    }
}
}
