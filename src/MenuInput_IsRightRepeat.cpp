#include "game/funcs.h"
extern "C" {
typedef unsigned char u8;
struct Slot { int a, n; };
struct S { char pad[0x8]; struct Slot slot[8]; };
extern struct S g_Pad;
int Pad_IsFastRepeat(void *, int);
u8 MenuInput_IsRightRepeat(u8 flag)
{
    u8 r = ((u8)(g_Pad.slot[3].n == 0) || Pad_IsFastRepeat(&g_Pad, 3) != 0) ? 1 : 0;
    if (r && flag) Se_Play(2);
    return r;
}
}
