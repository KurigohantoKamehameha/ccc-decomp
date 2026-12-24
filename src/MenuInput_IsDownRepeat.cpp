#include "game/menu_input_funcs.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/pad.h"
#include "game/se_ids.h"

extern "C" {
struct Slot {
    int a, n;
};

struct S {
    char pad[0x8];
    struct Slot slot[8];
};

unsigned char MenuInput_IsDownRepeat(unsigned char flag)
{
    unsigned char r = ((unsigned char)(((S *)&g_Pad)->slot[4].n == 0) || Pad_IsFastRepeat((PadRepeat *)((S *)&g_Pad), 4) != 0) ? 1 : 0;
    if (r && flag)
        Se_Play(SE_CURSOR);
    return r;
}
}
