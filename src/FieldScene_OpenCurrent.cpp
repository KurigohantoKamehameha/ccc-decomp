#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"

void FieldScene_OpenCurrent(void)
{
    if (g_FieldScene)
        FieldScene_Open((FieldScene *)g_FieldScene);
}
