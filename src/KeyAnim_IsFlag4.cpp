#include "game/key_anim.h"

extern "C" int KeyAnim_IsFlag4(KeyAnim *keyAnim)
{
    return ((unsigned int)(keyAnim->flags & 0x4) >> 2);
}
