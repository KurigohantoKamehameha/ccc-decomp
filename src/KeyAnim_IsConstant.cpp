#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

int KeyAnim_IsConstant(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x10) >> 4);
}
