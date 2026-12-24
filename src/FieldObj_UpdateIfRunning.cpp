#include "game/field_obj_funcs.h"

extern "C" int g_GameState;

void FieldObj_UpdateIfRunning(void)
{
    if (g_GameState != 0) {
        return;
    }
    FieldObj_UpdateManual();
    return;
}
