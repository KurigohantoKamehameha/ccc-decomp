#include "game/key_anim.h"

extern "C" void KeyAnim_Clear(KeyAnim *p0)
{
    p0->flags = 0;
    p0->time = 0.0f;
    p0->key = 0;
}
