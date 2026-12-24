#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/field_trigger_funcs.h"

int FieldTrigger_GetCurrentActor(void)
{
    int r0 = FieldTrigger_GetCurrent();
    if (r0 == 0) {
        return 0;
    }
    AreaShape *r1 = AreaShape_FindByShape((void *)r0);
    if (r1 == 0) {
        return 0;
    }
    return (*(int *)&r1->owner);
}
