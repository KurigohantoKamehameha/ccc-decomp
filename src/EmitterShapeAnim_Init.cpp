#include "game/vec.h"
#include "game/key_anim.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/key_anim_funcs.h"

extern "C" {
void EmitterShapeAnim_Init(ShapeKeyAnim *shapeKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)shapeKeyAnim);
    if (k) {
        shapeKeyAnim->size = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 8);
        shapeKeyAnim->rotation = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 0x14);
        KeyAnim_CheckKeys((KeyAnim *)shapeKeyAnim, k, 0x20);
    }
}
}
