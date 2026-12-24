#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

int KeyAnim_IsFlag2(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x2) >> 1);
}
