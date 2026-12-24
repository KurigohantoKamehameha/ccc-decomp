#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/treasure_funcs.h"

struct S2;

struct S2 {
    char pad0[0x28];
    int id;
};

int Treasure_OpenByGroup(Script *script, int p1)
{
    AreaShape *r0 = AreaShape_FindByGroup(p1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Treasure_Open((int)script, (((((S2 *)r0->shape)->id & 0xFFFF) << 16) >> 16));
    return r1;
}
