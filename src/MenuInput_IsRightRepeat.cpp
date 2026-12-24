#include "game/funcs.h"
extern "C" {

struct Slot {
    int a, n;
};

struct S {
    char pad[0x8];
    struct Slot slot[8];
};
extern struct S g_Pad;
int Pad_IsFastRepeat(void *, int);

unsigned char MenuInput_IsRightRepeat(unsigned char flag)
{
    unsigned char r = ((unsigned char)(g_Pad.slot[3].n == 0) || Pad_IsFastRepeat(&g_Pad, 3) != 0) ? 1 : 0;
    if (r && flag)
        Se_Play(2);
    return r;
}
}
