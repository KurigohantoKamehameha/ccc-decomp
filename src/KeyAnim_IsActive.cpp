#include "game/key_anim.h"

extern "C" int KeyAnim_IsActive(KeyAnim *p0)
{
    return (p0->flags & 0x1);
}
