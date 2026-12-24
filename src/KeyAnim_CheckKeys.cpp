#include "game/key_anim.h"

extern "C" {
unsigned short *KeyAnim_GetKey(int, unsigned char, int);

void KeyAnim_CheckKeys(struct KeyAnim *o, int a, unsigned char b)
{
    if (*KeyAnim_GetKey(a, b, 1) != 0x4000)
        o->flags |= 1;
    else
        o->flags |= 0x10;
}
}
