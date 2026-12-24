#include "game/funcs.h"
extern "C" int BgField_RequestSubMapPak(int, int, int, int);

extern "C" void Field_RequestSubMapPak(int p0, int p1, int p2)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_RequestSubMapPak(r0, p0, p1, p2);
    return;
}
