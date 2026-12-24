#include "game/funcs.h"
struct S1;

struct S1 {
    char pad0[0x8];
    int perfectFlags;
};

extern "C" void Field_RecordPerfectBattle(S1 *p0)
{
    if ((p0->perfectFlags & 0x1) == 0) {
        return;
    }
    int r0 = Var_Get(0);
    if (r0 != 0x83E) {
        return;
    }
    Flag_Set(0x1B3, 0x1);
    return;
}
