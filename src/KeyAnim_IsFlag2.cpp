#include "game/key_anim.h"

extern "C" int KeyAnim_IsFlag2(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x2) >> 1);
}
