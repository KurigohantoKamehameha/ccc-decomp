#include "game/vec.h"
#include "game/key_anim.h"

extern "C" {
void KeyAnim_Clear(struct ShapeKeyAnim *);
char *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(struct ShapeKeyAnim *, int, int);

void EmitterShapeAnim_Init(struct ShapeKeyAnim *o, int k)
{
    KeyAnim_Clear(o);
    if (k) {
        o->size = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 8);
        o->rotation = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 0x14);
        KeyAnim_CheckKeys(o, k, 0x20);
    }
}
}
