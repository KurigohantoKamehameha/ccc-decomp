#include "game/field_scene_funcs.h"

extern "C" int g_FieldScene;

int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = FieldScene_IsClosed(g_FieldScene);
    return r0;
}
