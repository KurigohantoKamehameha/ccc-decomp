#include "game/key_anim.h"
#include "game/key_anim_funcs.h"

int KeyAnim_IsActive(KeyAnim *keyAnim)
{
    return (keyAnim->flags & 0x1);
}
