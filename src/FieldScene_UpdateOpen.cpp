#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"

int FieldScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        return FieldScene_IsOpen(g_FieldScene);
    return 0;
}
