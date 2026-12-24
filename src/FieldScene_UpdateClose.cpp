#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"

int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = FieldScene_IsClosed((int)g_FieldScene);
    return r0;
}
