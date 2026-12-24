#include "game/funcs.h"
extern "C" int Field_LoadFld(int, int, int);

extern "C" void BgField_LoadCurrentFld(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    Field_LoadFld(r0, p0, p1);
    return;
}
