#include "game/key_anim.h"

extern "C" int KeyAnim_IsActive(KeyAnim *keyAnim)
{
    return (keyAnim->flags & 0x1);
}
