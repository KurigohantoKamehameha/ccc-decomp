#include "game/field_obj_funcs.h"
#include "game/save.h"

void FieldObj_UpdateIfRunning(void)
{
    if ((*(int *)&g_GameState) != 0) {
        return;
    }
    FieldObj_UpdateManual();
    return;
}
