#include "game/menu_input_funcs.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"

extern "C" {
struct Slot {
    int a, n;
};

struct S {
    char pad[0x8];
    struct Slot slot[8];
};
extern struct S g_Pad;

unsigned char MenuInput_IsRightRepeat(unsigned char flag)
{
    unsigned char r = ((unsigned char)(g_Pad.slot[3].n == 0) || Pad_IsFastRepeat((PadRepeat *)&g_Pad, 3) != 0) ? 1 : 0;
    if (r && flag)
        Se_Play(2);
    return r;
}
}
