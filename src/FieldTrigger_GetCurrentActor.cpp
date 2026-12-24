#include "game/area_shape.h"

extern "C" int FieldTrigger_GetCurrent();
extern "C" AreaShape *AreaShape_FindByShape(int);

extern "C" int FieldTrigger_GetCurrentActor(void)
{
    int r0 = FieldTrigger_GetCurrent();
    if (r0 == 0) {
        return 0;
    }
    AreaShape *r1 = AreaShape_FindByShape(r0);
    if (r1 == 0) {
        return 0;
    }
    return (*(int *)&r1->owner);
}
