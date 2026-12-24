#include "game/key_anim.h"

extern "C" int KeyAnim_IsConstant(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x10) >> 4);
}
