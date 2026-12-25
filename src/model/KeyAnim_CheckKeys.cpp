#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

extern "C" {
void KeyAnim_CheckKeys(KeyAnim *keyAnim, int keys, unsigned char stride)
{
    if (*(unsigned short *)KeyAnim_GetKey(keys, stride, 1) != 0x4000)
        keyAnim->flags |= 1;
    else
        keyAnim->flags |= 0x10;
}
}
