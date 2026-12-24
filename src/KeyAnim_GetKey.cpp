#include "game/key_anim_funcs.h"

int KeyAnim_GetKey(int p0, int p1, int p2)
{
    return (p0 + ((p1 & 0xFF) * p2));
}
