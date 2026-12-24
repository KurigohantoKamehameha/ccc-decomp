#include "game/funcs.h"
extern "C" int FieldScene_StartBattle(int, int, int, int, int, float);

extern "C" void Field_StartBattle(int p0, int p1, int p2, int p3, float x0)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    if (p1 == 0) {
        return;
    }
    FieldScene_StartBattle(r0, p0, p1, p2, p3, x0);
    return;
}
