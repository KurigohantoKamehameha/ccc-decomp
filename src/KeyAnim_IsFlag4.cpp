#include "game/key_anim.h"

extern "C" int KeyAnim_IsFlag4(KeyAnim *p0)
{
    return ((unsigned int)(p0->flags & 0x4) >> 2);
}
