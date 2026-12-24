#include "game/key_anim.h"

extern "C" int KeyAnim_IsFlag2(KeyAnim *p0)
{
    return ((unsigned int)(p0->flags & 0x2) >> 1);
}
