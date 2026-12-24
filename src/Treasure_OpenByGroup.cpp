#include "game/area_shape.h"
struct Script;

struct S2;

struct S2 {
    char pad0[0x28];
    int id;
};

extern "C" AreaShape *AreaShape_FindByGroup(int);
extern "C" int Treasure_Open(int, int);

extern "C" int Treasure_OpenByGroup(Script *script, int p1)
{
    AreaShape *r0 = AreaShape_FindByGroup(p1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Treasure_Open((int)script, (((((S2 *)r0->shape)->id & 0xFFFF) << 16) >> 16));
    return r1;
}
