#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"

void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        FieldScene_Close((int)g_FieldScene);
}
