#include "game/key_anim.h"

extern "C" int KeyAnim_IsConstant(KeyAnim *p0)
{
    return ((unsigned int)(p0->flags & 0x10) >> 4);
}
