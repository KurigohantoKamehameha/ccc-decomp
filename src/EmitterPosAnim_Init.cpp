#include "game/vec.h"
#include "game/key_anim.h"

extern "C" {
void KeyAnim_Clear(struct PosKeyAnim *);
char *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(struct PosKeyAnim *, int, int);

void EmitterPosAnim_Init(struct PosKeyAnim *o, int k)
{
    KeyAnim_Clear(o);
    if (k) {
        o->position = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8);
        KeyAnim_CheckKeys(o, k, 0x14);
    }
}
}
